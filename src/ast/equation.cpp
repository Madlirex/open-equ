#include "equation.hpp"

namespace ast
{
bool Equation::is_satisfied(const double epsilon) const { return std::abs(lhs->evaluate() - rhs->evaluate()) <= epsilon; }
}
