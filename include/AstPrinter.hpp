#pragma once
#include "Expr.hpp"
class AstPrinter final : public ExprVisitor {
public:
    std::string print(const Expr& expr);
    void visit(const NumberLiteral&) override;
    void visit(const BinaryOp&) override;
    void visit(const Variable&) override;
    void visit(const Assignment&) override;
    void visit(const Print&) override;
    void visit(const UnaryOp&) override;
private:
    std::string result_;
};
