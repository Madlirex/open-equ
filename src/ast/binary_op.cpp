#include "expression.hpp"
#include <madjson.h>
#include <memory>
#include <cmath>

#include "../json/json_helpers.hpp"

namespace ast
{
using namespace json;

std::unique_ptr<JsonNode> BinaryOp::to_json() const
{
    auto obj {std::make_unique<JsonObject>()};

    add_field(*obj, "op", op_name());
    obj->fields.emplace("lhs", lhs->to_json());
    obj->fields.emplace("rhs", rhs->to_json());

    return obj;
}

std::shared_ptr<BinaryOp> BinaryOp::from_json(const JsonObject& obj, const SymbolMap& symbols)
{
    const auto name = obj["op"].as_value<std::string>();

    auto lhs = Expression::from_json(obj["lhs"], symbols);
    auto rhs = Expression::from_json(obj["rhs"], symbols);

    if (name == "add") return std::make_shared<Add>(std::move(lhs), std::move(rhs));
    if (name == "subtract") return std::make_shared<Subtract>(std::move(lhs), std::move(rhs));
    if (name == "multiply") return std::make_shared<Multiply>(std::move(lhs), std::move(rhs));
    if (name == "divide") return std::make_shared<Divide>(std::move(lhs), std::move(rhs));
    if (name == "power") return std::make_shared<Power>(std::move(lhs), std::move(rhs));
    if (name == "root") return std::make_shared<Root>(std::move(lhs), std::move(rhs));

    throw std::runtime_error("Unknown binary operator: " + name);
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
    else { res = lhs->to_string(); }

    res += ' ';
    res += op_symbol();
    res += ' ';

    if (rhs->precedence() <= precedence())
    {
        res += '(';
        res += rhs->to_string();
        res += ')';
    }
    else { res += rhs->to_string(); }
    return res;
}

double Add::evaluate() const { return lhs->evaluate() + rhs->evaluate(); }
constexpr int Add::precedence() const { return 10; }
constexpr std::string_view Add::op_name() const { return "add"; }
constexpr std::string_view Add::op_symbol() const { return "+"; }

ExprPtr Add::invert_left(ExprPtr y, ExprPtr b) const { return std::make_shared<Subtract>(std::move(y), std::move(b)); }
ExprPtr Add::invert_right(ExprPtr y, ExprPtr a) const { return std::make_shared<Subtract>(std::move(y), std::move(a)); }

double Subtract::evaluate() const { return lhs->evaluate() - rhs->evaluate(); }
constexpr int Subtract::precedence() const { return 10; }
constexpr std::string_view Subtract::op_name() const { return "subtract"; }
constexpr std::string_view Subtract::op_symbol() const { return "-"; }

ExprPtr Subtract::invert_left(ExprPtr y, ExprPtr b) const { return std::make_shared<Add>(std::move(y), std::move(b)); }

ExprPtr Subtract::invert_right(ExprPtr y, ExprPtr a) const
{
    return std::make_shared<Subtract>(std::move(a), std::move(y));
}

double Multiply::evaluate() const { return lhs->evaluate() * rhs->evaluate(); }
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

double Divide::evaluate() const { return lhs->evaluate() / rhs->evaluate(); }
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

double Power::evaluate() const { return std::pow(lhs->evaluate(), rhs->evaluate()); }
constexpr int Power::precedence() const { return 30; }
constexpr std::string_view Power::op_name() const { return "power"; }
constexpr std::string_view Power::op_symbol() const { return "^"; }
ExprPtr Power::invert_left(ExprPtr y, ExprPtr b) const { return std::make_shared<Root>(std::move(y), std::move(b)); }
ExprPtr Power::invert_right(ExprPtr y, ExprPtr a) const { throw std::logic_error("Logarithm not implemented yet"); }

double Root::evaluate() const { return std::pow(lhs->evaluate(), 1.0 / rhs->evaluate()); }
constexpr int Root::precedence() const { return 30; }
constexpr std::string_view Root::op_name() const { return "root"; }
constexpr std::string_view Root::op_symbol() const { return "root"; }
ExprPtr Root::invert_left(ExprPtr y, ExprPtr b) const { return std::make_shared<Power>(std::move(y), std::move(b)); }
ExprPtr Root::invert_right(ExprPtr y, ExprPtr a) const { throw std::logic_error("Logarithm not implemented yet"); }
}
