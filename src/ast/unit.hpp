#pragma once

#include <memory>
#include <madjson.h>

#include "expression.hpp"

namespace ast
{
struct Unit : Symbol
{
    ExprPtr in_base_units;

    explicit Unit(std::string unit_symbol, const double scale_to_si = 1.0, ExprPtr base_expr = nullptr) :
        Symbol(std::move(unit_symbol), scale_to_si), in_base_units(std::move(base_expr)) {}

    [[nodiscard]] bool is_base_unit() const noexcept { return in_base_units == nullptr; }

    [[nodiscard]] std::unique_ptr<json::JsonObject> to_definition_json() const override;
};
}
