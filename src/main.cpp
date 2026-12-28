#include "expression.hpp"
#include <iostream>
#include <memory>

int main()
{
    using namespace ast;

    // 1. Create Symbols (keep raw non-owning pointers if you want to inspect/mutate them after moving!)
    auto m_owned = std::make_unique<Variable>("m", 10.0);
    m_owned->description = "Mass of the object (kg)";
    Variable* m = m_owned.get(); // Non-owning observer pointer

    auto g_owned = std::make_unique<Constant>("g", 9.81);
    g_owned->description = "Standard gravity (m/s^2)";

    auto f_owned = std::make_unique<Variable>("F", 15.0);
    f_owned->subscript = "f";
    f_owned->description = "Friction force (N)";

    std::cout << "=== Symbol Definition JSON ===\n";
    std::cout << m_owned->to_definition_json()->to_string() << '\n';
    std::cout << g_owned->to_definition_json()->to_string() << '\n';
    std::cout << f_owned->to_definition_json()->to_string() << "\n\n";

    // 2. Build expression: ((m * g) - F_f) + 5.0
    //    Expected value: (10.0 * 9.81) - 15.0 + 5.0 = 88.1
    ExprPtr weight    = std::make_unique<Multiply>(std::move(m_owned), std::move(g_owned));
    ExprPtr net_force = std::make_unique<Subtract>(std::move(weight), std::move(f_owned));
    ExprPtr expr      = std::make_unique<Add>(std::move(net_force), std::make_unique<Literal>(5.0));

    std::cout << "=== Original Expression ===\n";
    std::cout << "String : " << expr->to_string() << '\n';
    std::cout << "Value  : " << expr->evaluate() << " (expected 88.1)\n";
    std::cout << "JSON   : " << expr->to_json()->to_string() << "\n\n";

    // 3. Mutate m via its non-owning observer pointer
    m->value = 20.0;
    std::cout << "After m = 20.0 -> Value: " << expr->evaluate() << " (expected 186.2)\n\n";

    // 4. Test destructive algebraic inversion chain on: (m * g) - F_f = y (where y = 181.2)
    //    Since ExprPtr is unique_ptr, we std::move subtrees out of the old nodes as we peel layers!
    auto lhs = std::unique_ptr<BinaryOp>(
        static_cast<BinaryOp*>(static_cast<Add*>(expr.get())->lhs.release())
    ); // Takes ownership of (m * g) - F_f

    ExprPtr rhs = std::make_unique<Variable>("y", 181.2);

    // Step A: Peel off "- F_f" -> m * g = y + F_f
    ExprPtr next_lhs = std::move(lhs->lhs); // m * g
    rhs = lhs->invert_left(std::move(rhs), std::move(lhs->rhs)); // y + F_f
    lhs = std::unique_ptr<BinaryOp>(static_cast<BinaryOp*>(next_lhs.release()));

    // Step B: Peel off "* g" -> m = (y + F_f) / g
    next_lhs = std::move(lhs->lhs); // m
    rhs = lhs->invert_left(std::move(rhs), std::move(lhs->rhs)); // (y + F_f) / g

    std::cout << "=== Inverted Expression (solving for m) ===\n";
    std::cout << "String : " << next_lhs->to_string() << " = " << rhs->to_string() << '\n';
    std::cout << "Value  : m = " << rhs->evaluate() << " (expected 20.0)\n";
    std::cout << "JSON   : " << rhs->to_json()->to_string() << '\n';

    return 0;
}
