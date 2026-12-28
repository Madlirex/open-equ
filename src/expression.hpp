#pragma once
#include <memory>
#include <string>

namespace ast
{
struct Expression
{
    virtual ~Expression() = default;

    [[nodiscard]] virtual double evaluate() const = 0;
};

using ExprPtr = std::unique_ptr<Expression>;

struct Literal : Expression
{
    double value;
    explicit Literal(const double val) : value(val) {}

    [[nodiscard]] double evaluate() const override;
};

struct Variable : Expression
{
    std::string name;

    std::string subscript;
    std::string superscript;

    explicit Variable(std::string var_name) : name(std::move(var_name)) {}

    [[nodiscard]] double evaluate() const override;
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
    [[nodiscard]] double evaluate() const override;                             \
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
}
