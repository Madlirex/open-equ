#include "equation.hpp"

namespace ast
{
bool Equation::is_satisfied(const double epsilon) const
{
    return std::abs(lhs->evaluate() - rhs->evaluate()) <= epsilon;
}

std::string Equation::to_string() const { return lhs->to_string() + " = " + rhs->to_string(); }

std::unique_ptr<json::JsonObject> Equation::to_json() const
{
    auto obj = std::make_unique<json::JsonObject>();
    obj->fields.emplace("lhs", lhs->to_json());
    obj->fields.emplace("rhs", rhs->to_json());
    return obj;
}

Equation Equation::from_json(const json::JsonObject& obj, const SymbolMap& symbols)
{
    auto lhs = Expression::from_json(obj["lhs"], symbols);
    auto rhs = Expression::from_json(obj["rhs"], symbols);

    return Equation(std::move(lhs), std::move(rhs));
}
}
