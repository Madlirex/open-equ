#pragma once

#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <madjson.h>

namespace ast
{
struct Expression
{
    virtual ~Expression() = default;

    [[nodiscard]] virtual double evaluate() const = 0;
    [[nodiscard]] virtual std::string to_string() const = 0;
    [[nodiscard]] virtual std::unique_ptr<json::JsonNode> to_json() const = 0;
};

using ExprPtr = std::unique_ptr<Expression>;

#define AST_EXPRESSION_OVERRIDES                            \
    [[nodiscard]] double evaluate() const override;         \
    [[nodiscard]] std::string to_string() const override;   \
    [[nodiscard]] std::unique_ptr<json::JsonNode> to_json() const override

struct Literal : Expression
{
    double value;
    explicit Literal(const double val) : value(val) {}

    [[nodiscard]] double evaluate() const override;
};

struct Symbol : Expression
{
    uint64_t uid;
    double value;
    std::string name;
    std::string description;

    std::string subscript;
    std::string superscript;

    explicit Symbol(std::string sym_name, const double val) : uid(next_uid()), value(val), name(std::move(sym_name)) {}

    [[nodiscard]] double evaluate() const override;

private:
    [[nodiscard]] static uint64_t next_uid() noexcept
    {
        static std::atomic<uint64_t> counter {1};
        return counter.fetch_add(1, std::memory_order::relaxed);
    }
};

struct Variable : Symbol
{
    using Symbol::Symbol;
};

struct Constant : Symbol
{
    using Symbol::Symbol;
};

struct BinaryOp : Expression
{
    ExprPtr lhs;
    ExprPtr rhs;

    explicit BinaryOp(ExprPtr left, ExprPtr right) : lhs(std::move(left)), rhs(std::move(right)) {}

    [[nodiscard]] virtual ExprPtr invert_left(ExprPtr y, ExprPtr b) const = 0;
    [[nodiscard]] virtual ExprPtr invert_right(ExprPtr y, ExprPtr a) const = 0;
};

#define AST_BINARY_OP_OVERRIDES                                                 \
    using BinaryOp::BinaryOp;                                                   \
    AST_EXPRESSION_OVERRIDES;                                                   \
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

#undef AST_BINARY_OP_OVERRIDES
#undef AST_EXPRESSION_OVERRIDES
}
