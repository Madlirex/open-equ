#include "expression.hpp"
#include <string>
#include <madjson.h>

namespace
{
template <typename T>
void add_field(json::JsonObject& obj, std::string key, T val)
{
    obj.fields.emplace(std::move(key), std::make_unique<json::JsonValue<T>>(std::move(val)));
}
}

namespace ast
{
using namespace json;

double Literal::evaluate() const { return value; }
std::string Literal::to_string() const { return std::to_string(value); }
std::unique_ptr<JsonNode> Literal::to_json() const { return std::make_unique<JsonValue<double>>(value); }

double Symbol::evaluate() const { return value; }
std::string Symbol::to_string() const { return name + (subscript.empty() ? "" : "_" + subscript); }

std::unique_ptr<JsonNode> Symbol::to_json() const
{
    auto obj {std::make_unique<JsonObject>()};
    add_field(*obj, "uid", std::to_string(uid));
    return obj;
}

std::unique_ptr<JsonObject> Symbol::make_definition_json(const std::string_view type_name) const
{
    auto obj {std::make_unique<JsonObject>()};
    add_field(*obj, "type", std::string(type_name));
    add_field(*obj, "uid", std::to_string(uid));
    add_field(*obj, "name", name);
    add_field(*obj, "value", value);
    add_field(*obj, "subscript", subscript);
    add_field(*obj, "superscript", superscript);
    add_field(*obj, "description", description);
    return obj;
}

std::unique_ptr<JsonObject> Constant::to_definition_json() const { return make_definition_json("constant"); }
std::unique_ptr<JsonObject> Variable::to_definition_json() const { return make_definition_json("variable"); }
}
