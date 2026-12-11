#pragma once
#include "Expr.hpp"
#include "Token.hpp"
class Parser {
public:
    explicit Parser(std::vector<Token> tokens);
    Program parse();
private:
    std::vector<Token> tokens_;
    std::size_t pos_ = 0;
    const Token& peek() const;
    bool match(TokenType type);
    Token expect(TokenType type, const char* message);
    ExprPtr statement();
    ExprPtr expression();
    ExprPtr term();
    ExprPtr unary();
    ExprPtr primary();
};
