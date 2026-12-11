#include "Evaluator.hpp"
#include <limits>
#include <stdexcept>
namespace {
int checked(long long n) {
    if (n < std::numeric_limits<int>::min() || n > std::numeric_limits<int>::max()) throw std::runtime_error("Integer overflow");
    return static_cast<int>(n);
}
}
int Evaluator::evaluate(const Expr& e) { e.accept(*this); return result_; }
void Evaluator::execute(const Program& p) { for (const auto& e : p) evaluate(*e); }
void Evaluator::visit(const NumberLiteral& n) { result_=n.value; }
void Evaluator::visit(const Variable& n) {
    auto it=variables_.find(n.name);
    if(it==variables_.end()) throw std::runtime_error("Undefined variable: "+n.name);
    result_=it->second;
}
void Evaluator::visit(const Assignment& n) {
    bool exists=variables_.count(n.name)!=0;
    if(n.declaration && exists) throw std::runtime_error("Already declared: "+n.name);
    if(!n.declaration && !exists) throw std::runtime_error("Undefined variable: "+n.name);
    result_=evaluate(*n.value); variables_[n.name]=result_;
}
void Evaluator::visit(const Print& n) { out_ << evaluate(*n.value) << '\n'; }
void Evaluator::visit(const UnaryOp& n) { result_=checked(-static_cast<long long>(evaluate(*n.operand))); }
void Evaluator::visit(const BinaryOp& n) {
    long long l=evaluate(*n.left), r=evaluate(*n.right);
    switch(n.op) {
        case '+': result_=checked(l+r); break;
        case '-': result_=checked(l-r); break;
        case '*': result_=checked(l*r); break;
        case '/': if(r==0) throw std::runtime_error("Division by zero"); result_=checked(l/r); break;
        default: throw std::runtime_error("Unknown operator");
    }
}
