#include "expression.hpp"
#include <madjson.h>
#include "../json/json_helpers.hpp"

namespace ast
{
using namespace json;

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
    if (unit)
    {
        obj->fields.emplace("unit", unit->to_json());
    }
    else
    {
        add_field(*obj, "unit", nullptr);
    }
    add_field(*obj, "name", name);
    add_field(*obj, "value", value);
    add_field(*obj, "subscript", subscript);
    add_field(*obj, "superscript", superscript);
    add_field(*obj, "description", description);
    return obj;
}

std::shared_ptr<Symbol> Symbol::from_json(const JsonObject& obj, const SymbolMap& symbols)
{
    const auto uid = std::stoull(obj["uid"].as_value<std::string>());
    const auto it = symbols.find(uid);
    if (it == symbols.end())
        throw std::runtime_error("Unknown symbol uid: " + std::to_string(uid));
    return it->second;
}

std::shared_ptr<Symbol> Symbol::from_definition_json(const JsonObject& obj)
{
    const auto type = obj["type"].as_value<std::string>();
    const auto name = obj["name"].as_value<std::string>();
    const auto value = obj["value"].as_value<double>();

    std::shared_ptr<Symbol> sym;
    if (type == "constant") { sym = std::make_shared<Constant>(name, value); }
    else if (type == "variable") { sym = std::make_shared<Variable>(name, value); }
    else if (type == "unit") { sym = std::make_shared<Unit>(name, value); }
    else { throw std::runtime_error("Unexpected type for Symbol: " + type); }

    sym->uid = std::stoull(obj["uid"].as_value<std::string>());
    sym->subscript = obj["subscript"].as_value<std::string>();
    sym->superscript = obj["superscript"].as_value<std::string>();
    sym->description = obj["description"].as_value<std::string>();

    ensure_min_uid(sym->uid + 1);
    return sym;
}

std::unique_ptr<JsonObject> Constant::to_definition_json() const { return make_definition_json("constant"); }
std::unique_ptr<JsonObject> Variable::to_definition_json() const { return make_definition_json("variable"); }
std::unique_ptr<JsonObject> Unit::to_definition_json() const { return make_definition_json("unit"); }
}
