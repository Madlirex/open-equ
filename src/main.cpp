#include <iostream>
#include <memory>

#include "ast/equation.hpp"
#include "ast/expression.hpp"
#include "io/equation_io.hpp"

int main()
{
    using namespace ast;

    // 1. Base SI Units (unit == nullptr => is_base_unit() == true)
    auto unit_kg = std::make_shared<Unit>("kg", 1.0);
    unit_kg->description = "Kilogram (SI base unit of mass)";

    auto unit_m = std::make_shared<Unit>("m", 1.0);
    unit_m->description = "Meter (SI base unit of length)";

    auto unit_s = std::make_shared<Unit>("s", 1.0);
    unit_s->description = "Second (SI base unit of time)";

    // 2. Derived Units (unit holds an AST expression in terms of base units)
    //    Acceleration: m / s^2
    auto unit_accel = std::make_shared<Unit>(
        "m/s^2",
        1.0,
        std::make_shared<Divide>(
            unit_m,
            std::make_shared<Power>(unit_s, std::make_shared<Literal>(2.0))
        )
    );
    unit_accel->description = "Meters per second squared (acceleration)";

    //    Velocity: m / s
    auto unit_vel = std::make_shared<Unit>(
        "m/s",
        1.0,
        std::make_shared<Divide>(unit_m, unit_s)
    );
    unit_vel->description = "Meters per second (velocity)";

    //    Force (Newton): N = (kg * m) / s^2
    auto unit_N = std::make_shared<Unit>(
        "N",
        1.0,
        std::make_shared<Divide>(
            std::make_shared<Multiply>(unit_kg, unit_m),
            std::make_shared<Power>(unit_s, std::make_shared<Literal>(2.0))
        )
    );
    unit_N->description = "Newton (SI derived unit of force)";

    //    Energy (Joule): J = N * m
    auto unit_J = std::make_shared<Unit>(
        "J",
        1.0,
        std::make_shared<Multiply>(unit_N, unit_m)
    );
    unit_J->description = "Joule (SI derived unit of energy)";

    // 3. Physical Constants
    auto g = std::make_shared<Constant>("g", 9.81, unit_accel);
    g->description = "Standard acceleration due to gravity";

    // 4. Variables (each attached to its physical Unit)
    auto mass = std::make_shared<Variable>("m", 10.0, unit_kg);
    mass->description = "Mass of the object";

    auto force = std::make_shared<Variable>("F", 98.1, unit_N);
    force->description = "Gravitational force";

    auto velocity = std::make_shared<Variable>("v", 5.0, unit_vel);
    velocity->description = "Velocity of the object";

    auto height = std::make_shared<Variable>("h", 2.0, unit_m);
    height->description = "Height above ground";

    auto e_kin = std::make_shared<Variable>("E", 125.0, unit_J);
    e_kin->subscript = "k";
    e_kin->description = "Kinetic energy";

    auto e_pot = std::make_shared<Variable>("E", 196.2, unit_J);
    e_pot->subscript = "p";
    e_pot->description = "Gravitational potential energy";

    // 5. Equations
    //    Eq 1: F = m * g
    Equation eq_force(
        force,
        std::make_shared<Multiply>(mass, g)
    );

    //    Eq 2: E_k = 0.5 * m * v^2
    Equation eq_kinetic(
        e_kin,
        std::make_shared<Multiply>(
            std::make_shared<Literal>(0.5),
            std::make_shared<Multiply>(
                mass,
                std::make_shared<Power>(velocity, std::make_shared<Literal>(2.0))
            )
        )
    );

    //    Eq 3: E_p = m * g * h
    Equation eq_potential(
        e_pot,
        std::make_shared<Multiply>(
            std::make_shared<Multiply>(mass, g),
            height
        )
    );

    // 6. Assemble Document & Save to Disk
    io::Document doc;
    for (const SymbolPtr& sym : std::initializer_list<SymbolPtr>{
             unit_kg, unit_m, unit_s, unit_accel, unit_vel, unit_N, unit_J,
             g, mass, force, velocity, height, e_kin, e_pot})
    {
        doc.symbols.emplace(sym->uid, sym);
    }

    doc.equations.push_back(std::move(eq_force));
    doc.equations.push_back(std::move(eq_kinetic));
    doc.equations.push_back(std::move(eq_potential));

    const std::filesystem::path save_path = "saves/physics.json";
    io::save_document(save_path, doc);
    std::cout << "Saved physics document to: " << save_path << "\n\n";

    // 7. Load Back & Verify Everything Linked Properly
    const io::Document loaded = io::load_document(save_path);

    std::cout << "=== Loaded Symbols (" << loaded.symbols.size() << ") ===\n";
    for (const auto& [uid, sym] : loaded.symbols)
    {
        std::cout << "[" << uid << "] " << sym->to_string();
        if (sym->unit)
        {
            std::cout << "  (unit/base: " << sym->unit->to_string() << ")";
        }
        std::cout << "  = " << sym->evaluate() << '\n';
    }

    std::cout << "\n=== Loaded Equations (" << loaded.equations.size() << ") ===\n";
    for (const auto& eq : loaded.equations)
    {
        std::cout << eq.to_string()
                  << "  | satisfied: " << (eq.is_satisfied() ? "yes" : "no") << '\n';
    }

    return 0;
}
