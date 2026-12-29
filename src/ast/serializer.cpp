#include "serializer.hpp"

#include <memory>
#include <madjson.h>
#include <ranges>

#include "expression.hpp"
#include "unit.hpp"

namespace ast::serializer
{
std::unique_ptr<json::JsonArray> serialize_symbols(const SymbolMap& symbols)
{
    auto arr = std::make_unique<json::JsonArray>();
    arr->items.reserve(symbols.size());

    for (const auto& symbol : symbols | std::views::values) { arr->items.push_back(symbol->to_definition_json()); }

    return arr;
}

std::unique_ptr<json::JsonArray> serialize_equations(const std::vector<Equation>& equations)
{
    auto arr = std::make_unique<json::JsonArray>();
    arr->items.reserve(equations.size());

    for (const auto& equation : equations) { arr->items.push_back(equation.to_json()); }

    return arr;
}

SymbolMap deserialize_symbols(const json::JsonArray& json)
{
    std::unordered_map<uint64_t, SymbolPtr> map;
    map.reserve(json.size());

    for (const auto& node : json.items)
    {
        auto sym = Symbol::from_definition_json(node->as_object());
        const auto uid = sym->uid;
        map.emplace(uid, std::move(sym));
    }

    for (const auto& node : json.items)
    {
        const auto& obj = node->as_object();
        if (obj["type"].as_value<std::string>() != "unit")
        {
            continue;
        }

        const auto* base_node = obj.find("in_base_units");
        if (!base_node || base_node->type == json::NodeType::Null)
        {
            continue;
        }

        const auto uid = std::stoull(obj["uid"].as_value<std::string>());
        const auto unit = std::dynamic_pointer_cast<Unit>(map.at(uid));
        unit->in_base_units = Expression::from_json(*base_node, map);
    }

    return map;
}

std::vector<Equation> deserialize_equations(const json::JsonArray& json, const SymbolMap& symbols)
{
    std::vector<Equation> equations;
    equations.reserve(json.size());

    for (const auto& node : json.items) { equations.emplace_back(Equation::from_json(node->as_object(), symbols)); }

    return equations;
}
}
