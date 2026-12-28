#pragma once

#include <memory>
#include "expression.hpp"

namespace ast
{
struct Equation
{
    ExprPtr lhs;
    ExprPtr rhs;

    explicit Equation(ExprPtr left, ExprPtr right) : lhs(std::move(left)), rhs(std::move(right)) {}

    [[nodiscard]] bool is_satisfied(double epsilon = 1e-9) const;
    [[nodiscard]] std::string to_string() const;
    [[nodiscard]] std::unique_ptr<json::JsonObject> to_json() const;
    [[nodiscard]] static Equation from_json(const json::JsonObject& obj, const SymbolMap& symbols);
};
}
