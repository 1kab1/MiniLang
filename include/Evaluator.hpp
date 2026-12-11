#pragma once
#include "Expr.hpp"
#include <ostream>
#include <unordered_map>
class Evaluator final : public ExprVisitor {
public:
    explicit Evaluator(std::ostream& out) : out_(out) {}
    int evaluate(const Expr& expr);
    void execute(const Program& program);
    void visit(const NumberLiteral&) override;
    void visit(const BinaryOp&) override;
    void visit(const Variable&) override;
    void visit(const Assignment&) override;
    void visit(const Print&) override;
    void visit(const UnaryOp&) override;
private:
    std::ostream& out_;
    std::unordered_map<std::string,int> variables_;
    int result_ = 0;
};
