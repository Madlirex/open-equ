#pragma once

#include <memory>
#include <vector>
#include <madjson.h>
#include <unordered_map>

#include "equation.hpp"
#include "expression.hpp"

namespace ast::serializer
{

using SymbolPtr = std::shared_ptr<Symbol>;
using SymbolMap = std::unordered_map<uint64_t, SymbolPtr>;

[[nodiscard]] std::unique_ptr<json::JsonArray> serialize_symbols(const SymbolMap& symbols);
[[nodiscard]] std::unique_ptr<json::JsonArray> serialize_equations(const std::vector<Equation>& equations);

[[nodiscard]] SymbolMap deserialize_symbols(const json::JsonArray& json);
[[nodiscard]] std::vector<Equation> deserialize_equations(const json::JsonArray& json, const SymbolMap& symbols);

}