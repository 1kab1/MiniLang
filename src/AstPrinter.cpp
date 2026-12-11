#include "AstPrinter.hpp"
std::string AstPrinter::print(const Expr& e) { e.accept(*this); return result_; }
void AstPrinter::visit(const NumberLiteral& n) { result_=std::to_string(n.value); }
void AstPrinter::visit(const Variable& n) { result_=n.name; }
void AstPrinter::visit(const BinaryOp& n) {
    auto l=print(*n.left); auto r=print(*n.right);
    result_="("+std::string(1,n.op)+" "+l+" "+r+")";
}
void AstPrinter::visit(const Assignment& n) { auto v=print(*n.value); result_=(n.declaration?"(let ":"(set ")+n.name+" "+v+")"; }
void AstPrinter::visit(const Print& n) { auto v=print(*n.value); result_="(print "+v+")"; }
void AstPrinter::visit(const UnaryOp& n) { auto v=print(*n.operand); result_="(- "+v+")"; }
