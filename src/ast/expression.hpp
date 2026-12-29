#pragma once

#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <madjson.h>

namespace ast
{
struct Symbol;
using SymbolPtr = std::shared_ptr<Symbol>;
using SymbolMap = std::unordered_map<uint64_t, SymbolPtr>;

struct Expression
{
    virtual ~Expression() = default;

    [[nodiscard]] constexpr virtual int precedence() const { return 100; }

    [[nodiscard]] virtual double evaluate() const = 0;
    [[nodiscard]] virtual std::string to_string() const = 0;
    [[nodiscard]] virtual std::unique_ptr<json::JsonNode> to_json() const = 0;

    [[nodiscard]] static std::shared_ptr<Expression> from_json(const json::JsonNode& json, const SymbolMap& symbols);
};

using ExprPtr = std::shared_ptr<Expression>;

#define AST_EXPRESSION_OVERRIDES                                            \
    [[nodiscard]] double evaluate() const override;                         \
    [[nodiscard]] std::string to_string() const override;                   \
    [[nodiscard]] std::unique_ptr<json::JsonNode> to_json() const override

struct Literal : Expression
{
    double value;
    explicit Literal(const double val) : value(val) {}

    AST_EXPRESSION_OVERRIDES;
};

struct Symbol : Expression
{
    uint64_t uid;
    double value;
    std::string name;
    std::string description;

    std::string subscript;
    std::string superscript;

    explicit Symbol(std::string sym_name, const double val = 0.0) : uid(next_uid()), value(val),
                                                                    name(std::move(sym_name)) {}

    AST_EXPRESSION_OVERRIDES;

    [[nodiscard]] virtual std::unique_ptr<json::JsonObject> to_definition_json() const = 0;

    [[nodiscard]] static std::shared_ptr<Symbol> from_json(const json::JsonObject& obj, const SymbolMap& symbols);
    [[nodiscard]] static std::shared_ptr<Symbol> from_definition_json(const json::JsonObject& obj);

protected:
    [[nodiscard]] std::unique_ptr<json::JsonObject> make_definition_json(std::string_view type_name) const;

private:
    static std::atomic<uint64_t>& uid_counter() noexcept
    {
        static std::atomic<uint64_t> counter {1};
        return counter;
    }

    [[nodiscard]] static uint64_t next_uid() noexcept { return uid_counter().fetch_add(1, std::memory_order::relaxed); }

    static void ensure_min_uid(const uint64_t value) noexcept
    {
        uint64_t current = uid_counter().load(std::memory_order::relaxed);
        while (current < value && !uid_counter().compare_exchange_weak(current, value, std::memory_order::relaxed)) {}
    }
};

struct Variable : Symbol
{
    using Symbol::Symbol;

    [[nodiscard]] std::unique_ptr<json::JsonObject> to_definition_json() const override;
};

struct Constant : Symbol
{
    using Symbol::Symbol;

    [[nodiscard]] std::unique_ptr<json::JsonObject> to_definition_json() const override;
};

struct Unit : Symbol
{
    ExprPtr in_base_units;

    explicit Unit(std::string unit_symbol, const double scale_to_si = 1.0, ExprPtr base_expr = nullptr) :
        Symbol(std::move(unit_symbol), scale_to_si), in_base_units(std::move(base_expr)) {}

    [[nodiscard]] bool is_base_unit() const noexcept { return in_base_units == nullptr; }

    [[nodiscard]] std::unique_ptr<json::JsonObject> to_definition_json() const override;
};

struct BinaryOp : Expression
{
    ExprPtr lhs;
    ExprPtr rhs;

    explicit BinaryOp(ExprPtr left, ExprPtr right) : lhs(std::move(left)), rhs(std::move(right)) {}

    [[nodiscard]] std::string to_string() const override;
    [[nodiscard]] std::unique_ptr<json::JsonNode> to_json() const override;

    [[nodiscard]] constexpr virtual std::string_view op_symbol() const = 0;
    [[nodiscard]] constexpr virtual std::string_view op_name() const = 0;

    [[nodiscard]] virtual ExprPtr invert_left(ExprPtr y, ExprPtr b) const = 0;
    [[nodiscard]] virtual ExprPtr invert_right(ExprPtr y, ExprPtr a) const = 0;

    [[nodiscard]] static std::shared_ptr<BinaryOp> from_json(const json::JsonObject& obj, const SymbolMap& symbols);
};

#define AST_BINARY_OP_OVERRIDES                                                 \
    using BinaryOp::BinaryOp;                                                   \
    [[nodiscard]] double evaluate() const override;                   \
    [[nodiscard]] constexpr int precedence() const override;                    \
    [[nodiscard]] constexpr std::string_view op_symbol() const override;        \
    [[nodiscard]] constexpr std::string_view op_name() const override;          \
    [[nodiscard]] ExprPtr invert_left(ExprPtr y, ExprPtr b) const override;     \
    [[nodiscard]] ExprPtr invert_right(ExprPtr y, ExprPtr a) const override

struct Add : BinaryOp
{
    AST_BINARY_OP_OVERRIDES;
};

struct Subtract : BinaryOp
{
    AST_BINARY_OP_OVERRIDES;
};

struct Multiply : BinaryOp
{
    AST_BINARY_OP_OVERRIDES;
};

struct Divide : BinaryOp
{
    AST_BINARY_OP_OVERRIDES;
};

struct Power : BinaryOp
{
    AST_BINARY_OP_OVERRIDES;
};

struct Root : BinaryOp
{
    AST_BINARY_OP_OVERRIDES;
};

#undef AST_BINARY_OP_OVERRIDES
#undef AST_EXPRESSION_OVERRIDES
}
