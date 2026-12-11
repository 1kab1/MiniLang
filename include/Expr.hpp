#pragma once
#include "ExprVisitor.hpp"
#include <memory>
#include <string>
#include <utility>
#include <vector>
struct Expr {
    virtual ~Expr() = default;
    virtual void accept(ExprVisitor& v) const = 0;
};
using ExprPtr = std::unique_ptr<Expr>;
using Program = std::vector<ExprPtr>;
struct NumberLiteral final : Expr {
    int value;
    explicit NumberLiteral(int n) : value(n) {}
    void accept(ExprVisitor& v) const override { v.visit(*this); }
};
struct BinaryOp final : Expr {
    char op; ExprPtr left, right;
    BinaryOp(char o, ExprPtr l, ExprPtr r) : op(o), left(std::move(l)), right(std::move(r)) {}
    void accept(ExprVisitor& v) const override { v.visit(*this); }
};
struct Variable final : Expr {
    std::string name;
    explicit Variable(std::string n) : name(std::move(n)) {}
    void accept(ExprVisitor& v) const override { v.visit(*this); }
};
struct Assignment final : Expr {
    std::string name; ExprPtr value; bool declaration;
    Assignment(std::string n, ExprPtr e, bool d) : name(std::move(n)), value(std::move(e)), declaration(d) {}
    void accept(ExprVisitor& v) const override { v.visit(*this); }
};
struct Print final : Expr {
    ExprPtr value;
    explicit Print(ExprPtr e) : value(std::move(e)) {}
    void accept(ExprVisitor& v) const override { v.visit(*this); }
};
struct UnaryOp final : Expr {
    char op; ExprPtr operand;
    UnaryOp(char o, ExprPtr e) : op(o), operand(std::move(e)) {}
    void accept(ExprVisitor& v) const override { v.visit(*this); }
};
