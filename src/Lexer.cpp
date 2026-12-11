#include "Lexer.hpp"
#include <cctype>
#include <stdexcept>
std::vector<Token> Lexer::tokenize() {
    pos_ = 0;
    std::vector<Token> tokens;
    while (pos_ < source_.size()) {
        auto start = pos_;
        unsigned char c = source_[pos_++];
        if (std::isspace(c)) continue;
        TokenType type;
        if (std::isdigit(c)) {
            while (pos_ < source_.size() && std::isdigit(static_cast<unsigned char>(source_[pos_]))) ++pos_;
            type = TokenType::Number;
        } else if (std::isalpha(c) || c == '_') {
            while (pos_ < source_.size() && (std::isalnum(static_cast<unsigned char>(source_[pos_])) || source_[pos_] == '_')) ++pos_;
            auto word = source_.substr(start, pos_-start);
            type = word == "let" ? TokenType::Let : word == "print" ? TokenType::Print : TokenType::Identifier;
        } else {
            switch(c) {
                case '+': type=TokenType::Plus; break;
                case '-': type=TokenType::Minus; break;
                case '*': type=TokenType::Star; break;
                case '/': type=TokenType::Slash; break;
                case '=': type=TokenType::Equal; break;
                case '(': type=TokenType::LeftParen; break;
                case ')': type=TokenType::RightParen; break;
                case ';': type=TokenType::Semicolon; break;
                default: throw std::runtime_error("Unexpected character at offset " + std::to_string(start));
            }
        }
        tokens.push_back({type, std::string(source_.substr(start,pos_-start)),start});
    }
    tokens.push_back({TokenType::EndOfFile,"",pos_});
    return tokens;
}
