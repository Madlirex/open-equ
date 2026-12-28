#pragma once

#include <filesystem>
#include <vector>
#include <unordered_map>

#include "../ast/equation.hpp"
#include "../ast/expression.hpp"

namespace io
{

struct Document
{
    std::vector<ast::Equation> equations;
    ast::SymbolMap symbols;
};

void save_document(const std::filesystem::path& path, const Document& doc);
[[nodiscard]] Document load_document(const std::filesystem::path& path);

}