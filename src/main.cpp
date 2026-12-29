#include <iostream>
#include <memory>

#include "ast/equation.hpp"
#include "ast/expression.hpp"
#include "io/equation_io.hpp"
#include "io/file_utils.hpp"

int main()
{
    using namespace ast;

    // 1. Create Variables and Constants
    auto F = std::make_shared<Variable>("F", 83.1);
    F->description = "Net force acting on the body (N)";

    auto m = std::make_shared<Variable>("m", 10.0);
    m->description = "Mass of the body (kg)";

    auto g = std::make_shared<Constant>("g", 9.81);
    g->description = "Standard acceleration due to gravity (m/s^2)";

    auto F_f = std::make_shared<Variable>("F", 15.0);
    F_f->subscript = "f";
    F_f->description = "Kinetic friction force (N)";

    auto a = std::make_shared<Variable>("a", 8.31);
    a->description = "Acceleration of the body (m/s^2)";

    // 2. Build Equations sharing the exact same Symbol instances
    //    Equation 1: F = m * g - F_f
    Equation eq1(
        F,
        std::make_shared<Subtract>(
            std::make_shared<Multiply>(m, g),
            F_f
        )
    );

    //    Equation 2: a = F / m
    Equation eq2(
        a,
        std::make_shared<Divide>(F, m)
    );

    // 3. Populate io::Document (adjust field order if equations comes before symbols in your struct)
    io::Document doc;
    doc.symbols.emplace(F->uid, F);
    doc.symbols.emplace(m->uid, m);
    doc.symbols.emplace(g->uid, g);
    doc.symbols.emplace(F_f->uid, F_f);
    doc.symbols.emplace(a->uid, a);

    doc.equations.push_back(std::move(eq1));
    doc.equations.push_back(std::move(eq2));

    // 4. Save to disk
    const std::filesystem::path save_path = "saves/mechanics.json";
    io::save_document(save_path, doc);
    std::cout << "Saved document to: " << save_path << "\n\n";

    // 5. Load back from disk & verify
    const io::Document loaded = io::load_document(save_path);

    std::cout << "=== Loaded Symbols (" << loaded.symbols.size() << ") ===\n";
    for (const auto& [uid, sym] : loaded.symbols)
    {
        std::cout << "[" << uid << "] " << sym->to_string()
                  << " = " << sym->evaluate()
                  << " (" << sym->description << ")\n";
    }

    std::cout << "\n=== Loaded Equations (" << loaded.equations.size() << ") ===\n";
    for (const auto& eq : loaded.equations)
    {
        std::cout << eq.to_string()
                  << "  | satisfied: " << (eq.is_satisfied() ? "yes" : "no") << '\n';
    }

    // 6. Verify shared pointer re-linking across loaded equations:
    //    Mutating 'm' in loaded.symbols updates BOTH loaded equations automatically!
    loaded.symbols.at(m->uid)->value = 20.0;
    std::cout << "\nAfter mutating loaded 'm' to 20.0:\n";
    for (const auto& eq : loaded.equations)
    {
        std::cout << eq.to_string()
                  << "  | LHS = " << eq.lhs->evaluate()
                  << ", RHS = " << eq.rhs->evaluate() << '\n';
    }

    return 0;
}
