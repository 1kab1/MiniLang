#pragma once
struct NumberLiteral; struct BinaryOp; struct Variable; struct Assignment; struct Print; struct UnaryOp;
class ExprVisitor {
public:
    virtual ~ExprVisitor() = default;
    virtual void visit(const NumberLiteral&) = 0;
    virtual void visit(const BinaryOp&) = 0;
    virtual void visit(const Variable&) = 0;
    virtual void visit(const Assignment&) = 0;
    virtual void visit(const Print&) = 0;
    virtual void visit(const UnaryOp&) = 0;
};
