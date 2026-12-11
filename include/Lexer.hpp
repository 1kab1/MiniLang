#pragma once
#include "Token.hpp"
#include <string_view>
#include <vector>
class Lexer {
public:
    // The source must outlive the lexer; returned tokens own their text.
    explicit Lexer(std::string_view source) : source_(source) {}
    std::vector<Token> tokenize();
private:
    std::string_view source_;
    std::size_t pos_ = 0;
};
