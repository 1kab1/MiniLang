#include <gtest/gtest.h>
#include "Lexer.hpp"
#include "Parser.hpp"
#include "AstPrinter.hpp"
static std::string tree(const char* s) { auto p=Parser(Lexer(s).tokenize()).parse(); return AstPrinter().print(*p.at(0)); }
TEST(Parser, Precedence) { EXPECT_EQ(tree("2+3*4;"),"(+ 2 (* 3 4))"); }
TEST(Parser, Parentheses) { EXPECT_EQ(tree("(2+3)*4;"),"(* (+ 2 3) 4)"); }
TEST(Parser, Associativity) { EXPECT_EQ(tree("8-3-2;"),"(- (- 8 3) 2)"); }
TEST(Parser, Unary) { EXPECT_EQ(tree("-2*3;"),"(* (- 2) 3)"); }
TEST(Parser, Declaration) { EXPECT_EQ(tree("let x=2;"),"(let x 2)"); }
TEST(Parser, SyntaxErrors) { EXPECT_THROW(tree("2+;"),std::runtime_error);
    EXPECT_THROW(tree("(2+3;"),std::runtime_error);
    EXPECT_THROW(tree("2"),std::runtime_error); }

