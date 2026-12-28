#include "ast/expression.hpp"
#include <iostream>
#include <memory>

int main()
{
    using namespace ast;

    auto m = std::make_shared<Variable>("m", 10.0);
    m->description = "Mass of the object (kg)";

    auto g = std::make_shared<Constant>("g", 9.81);
    g->description = "Standard gravity (m/s^2)";

    auto f_friction = std::make_shared<Variable>("F", 15.0);
    f_friction->subscript = "f";
    f_friction->description = "Friction force (N)";

    // Build: ((m * g) - F_f) + 5.0
    auto weight    = std::make_shared<Multiply>(m, g);
    auto net_force = std::make_shared<Subtract>(weight, f_friction);
    auto expr      = std::make_shared<Add>(net_force, std::make_shared<Literal>(5.0));

    std::cout << "=== Original Expression ===\n";
    std::cout << "String : " << expr->to_string() << '\n';
    std::cout << "Value  : " << expr->evaluate() << " (expected 88.1)\n";
    std::cout << "JSON   : " << expr->to_json()->to_string() << "\n\n";

    m->value = 20.0;
    std::cout << "After m = 20.0 -> Value: " << expr->evaluate() << " (expected 186.2)\n\n";

    // Solve (m * g) - F_f = y for m (zero .release() or raw casts needed with shared_ptr!)
    ExprPtr lhs = net_force;
    ExprPtr rhs = std::make_shared<Variable>("y", 181.2);

    while (auto bin = std::dynamic_pointer_cast<BinaryOp>(lhs))
    {
        // Peel left side (since m is on the left branch of both Subtract and Multiply)
        rhs = bin->invert_left(rhs, bin->rhs);
        lhs = bin->lhs;
    }

    std::cout << "=== Inverted Expression (solving for m) ===\n";
    std::cout << "String : " << lhs->to_string() << " = " << rhs->to_string() << '\n';
    std::cout << "Value  : m = " << rhs->evaluate() << " (expected 20.0)\n";
    std::cout << "JSON   : " << rhs->to_json()->to_string() << '\n';

    return 0;
}
