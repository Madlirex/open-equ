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

constexpr double Literal::evaluate() const { return value; }
std::string Literal::to_string() const { return std::to_string(value); }
std::unique_ptr<JsonNode> Literal::to_json() const { return std::make_unique<JsonValue<double>>(value); }

constexpr double Symbol::evaluate() const { return value; }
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

std::unique_ptr<JsonNode> BinaryOp::to_json() const
{
    auto obj {std::make_unique<JsonObject>()};

    add_field(*obj, "op", op_name());
    obj->fields.emplace("lhs", lhs->to_json());
    obj->fields.emplace("rhs", rhs->to_json());

    return obj;
}
std::string BinaryOp::to_string() const
{
    std::string res;
    if (lhs->precedence() < precedence())
    {
        res += '(';
        res += lhs->to_string();
        res += ')';
    }
    else
    {
        res = lhs->to_string();
    }

    res += ' ';
    res += op_symbol();
    res += ' ';

    if (rhs->precedence() <= precedence())
    {
        res += '(';
        res += rhs->to_string();
        res += ')';
    }
    else
    {
        res += rhs->to_string();
    }
    return res;
}

constexpr double Add::evaluate() const { return lhs->evaluate() + rhs->evaluate(); }
constexpr int Add::precedence() const { return 10; }
constexpr std::string_view Add::op_name() const { return "add"; }
constexpr std::string_view Add::op_symbol() const { return "+"; }

ExprPtr Add::invert_left(ExprPtr y, ExprPtr b) const { return std::make_shared<Subtract>(std::move(y), std::move(b)); }
ExprPtr Add::invert_right(ExprPtr y, ExprPtr a) const { return std::make_shared<Subtract>(std::move(y), std::move(a)); }

constexpr double Subtract::evaluate() const { return lhs->evaluate() - rhs->evaluate(); }
constexpr int Subtract::precedence() const { return 10; }
constexpr std::string_view Subtract::op_name() const { return "subtract"; }
constexpr std::string_view Subtract::op_symbol() const { return "-"; }

ExprPtr Subtract::invert_left(ExprPtr y, ExprPtr b) const { return std::make_shared<Add>(std::move(y), std::move(b)); }

ExprPtr Subtract::invert_right(ExprPtr y, ExprPtr a) const
{
    return std::make_shared<Subtract>(std::move(a), std::move(y));
}

constexpr double Multiply::evaluate() const { return lhs->evaluate() * rhs->evaluate(); }
constexpr int Multiply::precedence() const { return 20; }
constexpr std::string_view Multiply::op_name() const { return "multiply"; }
constexpr std::string_view Multiply::op_symbol() const { return "*"; }

ExprPtr Multiply::invert_left(ExprPtr y, ExprPtr b) const
{
    return std::make_shared<Divide>(std::move(y), std::move(b));
}

ExprPtr Multiply::invert_right(ExprPtr y, ExprPtr a) const
{
    return std::make_shared<Divide>(std::move(y), std::move(a));
}

constexpr double Divide::evaluate() const { return lhs->evaluate() / rhs->evaluate(); }
constexpr int Divide::precedence() const { return 20; }
constexpr std::string_view Divide::op_name() const { return "divide"; }
constexpr std::string_view Divide::op_symbol() const { return "/"; }

ExprPtr Divide::invert_left(ExprPtr y, ExprPtr b) const
{
    return std::make_shared<Multiply>(std::move(y), std::move(b));
}

ExprPtr Divide::invert_right(ExprPtr y, ExprPtr a) const
{
    return std::make_shared<Divide>(std::move(a), std::move(y));
}

//endregion
}
