#include "expression.hpp"
#include <string>
#include <utility>
#include <madjson.h>

namespace
{
template <typename T>
void add_field(json::JsonObject& obj, std::string key, T val)
{
    if constexpr (std::is_convertible_v<T, std::string_view>)
    {
        obj.fields.emplace(std::move(key), std::make_unique<json::JsonValue<std::string>>(std::string(std::move(val))));
    }
    else if constexpr (std::is_arithmetic_v<T> && !std::is_same_v<T, bool>)
    {
        obj.fields.emplace(std::move(key), std::make_unique<json::JsonValue<double>>(static_cast<double>(val)));
    }
    else { obj.fields.emplace(std::move(key), std::make_unique<json::JsonValue<T>>(std::move(val))); }
}
}

namespace ast
{
using namespace json;

//region Non-Op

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

//endregion

//region Binary-Op

std::unique_ptr<JsonObject> BinaryOp::make_json(const std::string_view op_name) const
{
    auto obj {std::make_unique<JsonObject>()};

    add_field(*obj, "op", std::string(op_name));
    obj->fields.emplace("lhs", lhs->to_json());
    obj->fields.emplace("rhs", rhs->to_json());

    return obj;
}

double Add::evaluate() const { return lhs->evaluate() + rhs->evaluate(); }
std::string Add::to_string() const { return lhs->to_string() + " + " + rhs->to_string(); }
std::unique_ptr<JsonNode> Add::to_json() const { return make_json("add"); }

ExprPtr Add::invert_left(ExprPtr y, ExprPtr b) const { return std::make_unique<Subtract>(std::move(y), std::move(b)); }
ExprPtr Add::invert_right(ExprPtr y, ExprPtr a) const { return std::make_unique<Subtract>(std::move(y), std::move(a)); }

double Subtract::evaluate() const { return lhs->evaluate() - rhs->evaluate(); }
std::string Subtract::to_string() const { return lhs->to_string() + "-" + rhs->to_string(); }
std::unique_ptr<JsonNode> Subtract::to_json() const { return make_json("subtract"); }

ExprPtr Subtract::invert_left(ExprPtr y, ExprPtr b) const { return std::make_unique<Add>(std::move(y), std::move(b)); }

ExprPtr Subtract::invert_right(ExprPtr y, ExprPtr a) const
{
    return std::make_unique<Subtract>(std::move(a), std::move(y));
}

double Multiply::evaluate() const { return lhs->evaluate() * rhs->evaluate(); }
std::string Multiply::to_string() const { return lhs->to_string() + " * " + rhs->to_string(); }
std::unique_ptr<JsonNode> Multiply::to_json() const { return make_json("multiply"); }

ExprPtr Multiply::invert_left(ExprPtr y, ExprPtr b) const
{
    return std::make_unique<Divide>(std::move(y), std::move(b));
}

ExprPtr Multiply::invert_right(ExprPtr y, ExprPtr a) const
{
    return std::make_unique<Divide>(std::move(y), std::move(a));
}

double Divide::evaluate() const { return lhs->evaluate() / rhs->evaluate(); }
std::string Divide::to_string() const { return lhs->to_string() + " / " + rhs->to_string(); }
std::unique_ptr<JsonNode> Divide::to_json() const { return make_json("divide"); }

ExprPtr Divide::invert_left(ExprPtr y, ExprPtr b) const
{
    return std::make_unique<Multiply>(std::move(y), std::move(b));
}

ExprPtr Divide::invert_right(ExprPtr y, ExprPtr a) const
{
    return std::make_unique<Divide>(std::move(a), std::move(y));
}

//endregion
}
