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
}
