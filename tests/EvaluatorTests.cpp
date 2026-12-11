#include <gtest/gtest.h>
#include "Lexer.hpp"
#include "Parser.hpp"
#include "Evaluator.hpp"
#include <sstream>
static std::string run(const char* s) { auto p=Parser(Lexer(s).tokenize()).parse(); std::ostringstream out; Evaluator(out).execute(p); return out.str(); }
TEST(Evaluator, Program) { EXPECT_EQ(run("let x=5*(3+2); let y=x/5; print(x); print(y+2); x=x+10; print(x);"),"25\n7\n35\n"); }
TEST(Evaluator, Arithmetic) { EXPECT_EQ(run("print(2+3*4); print(-7/2); print(8-3-2);"),"14\n-3\n3\n"); }
TEST(Evaluator, DivisionByZero) { EXPECT_THROW(run("print(1/0);"),std::runtime_error); }
TEST(Evaluator, Undefined) { EXPECT_THROW(run("print(x);"),std::runtime_error);
    EXPECT_THROW(run("x=1;"),std::runtime_error); }
TEST(Evaluator, Redeclaration) { EXPECT_THROW(run("let x=1; let x=2;"),std::runtime_error); }
TEST(Evaluator, Overflow) { EXPECT_THROW(run("print(2147483647+1);"),std::runtime_error); }

