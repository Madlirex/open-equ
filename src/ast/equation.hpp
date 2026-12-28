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
};
}