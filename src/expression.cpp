#include "expression.hpp"

namespace ast
{
double Literal::evaluate() const { return value; }
}
