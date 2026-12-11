#include "Parser.hpp"
#include <stdexcept>
Parser::Parser(std::vector<Token> tokens) : tokens_(std::move(tokens)) {
    if (tokens_.empty() || tokens_.back().type != TokenType::EndOfFile) throw std::invalid_argument("Missing EOF token");
}
const Token& Parser::peek() const { return tokens_.at(pos_); }
bool Parser::match(TokenType t) { if (peek().type != t) return false; ++pos_; return true; }
Token Parser::expect(TokenType t, const char* message) {
    if (peek().type != t) throw std::runtime_error(std::string(message)+" at offset "+std::to_string(peek().offset));
    return tokens_.at(pos_++);
}
Program Parser::parse() {
    Program result;
    while (peek().type != TokenType::EndOfFile) result.push_back(statement());
    return result;
}
ExprPtr Parser::statement() {
    bool declaration = match(TokenType::Let);
    ExprPtr result;
    if (declaration || (peek().type == TokenType::Identifier && tokens_.at(pos_+1).type == TokenType::Equal)) {
        auto name = expect(TokenType::Identifier,"Expected variable name").lexeme;
        expect(TokenType::Equal,"Expected '='");
        result = std::make_unique<Assignment>(name,expression(),declaration);
    } else if (match(TokenType::Print)) {
        expect(TokenType::LeftParen,"Expected '('");
        result = std::make_unique<Print>(expression());
        expect(TokenType::RightParen,"Expected ')'");
    } else result = expression();
    expect(TokenType::Semicolon,"Expected ';'");
    return result;
}
ExprPtr Parser::expression() {
    auto left = term();
    while (peek().type == TokenType::Plus || peek().type == TokenType::Minus) {
        char op = tokens_[pos_++].lexeme[0];
        auto right = term();
        left = std::make_unique<BinaryOp>(op,std::move(left),std::move(right));
    }
    return left;
}
ExprPtr Parser::term() {
    auto left = unary();
    while (peek().type == TokenType::Star || peek().type == TokenType::Slash) {
        char op = tokens_[pos_++].lexeme[0];
        auto right = unary();
        left = std::make_unique<BinaryOp>(op,std::move(left),std::move(right));
    }
    return left;
}
ExprPtr Parser::unary() {
    if (match(TokenType::Minus)) return std::make_unique<UnaryOp>('-',unary());
    return primary();
}
ExprPtr Parser::primary() {
    if (peek().type == TokenType::Number) return std::make_unique<NumberLiteral>(std::stoi(tokens_[pos_++].lexeme));
    if (peek().type == TokenType::Identifier) return std::make_unique<Variable>(tokens_[pos_++].lexeme);
    if (match(TokenType::LeftParen)) {
        auto e = expression(); expect(TokenType::RightParen,"Expected ')'"); return e;
    }
    throw std::runtime_error("Expected expression at offset "+std::to_string(peek().offset));
}
