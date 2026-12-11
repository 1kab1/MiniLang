#pragma once
#include <string>
#include <cstddef>
enum class TokenType { Number, Identifier, Let, Print, Plus, Minus, Star, Slash, Equal, LeftParen, RightParen, Semicolon, EndOfFile };
struct Token { TokenType type; std::string lexeme; std::size_t offset; };
