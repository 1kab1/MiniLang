#include <gtest/gtest.h>
#include "Lexer.hpp"
TEST(Lexer, TokenSequence) {
    auto t=Lexer("let x = 5 * (3 + 2);").tokenize();
    std::vector<TokenType> expected={TokenType::Let,TokenType::Identifier,TokenType::Equal,TokenType::Number,TokenType::Star,TokenType::LeftParen,TokenType::Number,TokenType::Plus,TokenType::Number,TokenType::RightParen,TokenType::Semicolon,TokenType::EndOfFile};
    ASSERT_EQ(t.size(),expected.size());
    for(std::size_t i=0;i<t.size();++i) EXPECT_EQ(t[i].type,expected[i]);
    EXPECT_EQ(t[1].lexeme,"x"); EXPECT_EQ(t[1].offset,4u);
}
TEST(Lexer, WordsAndNumbers) { auto t=Lexer("letdown _x12 123").tokenize(); EXPECT_EQ(t[0].type,TokenType::Identifier); EXPECT_EQ(t[1].lexeme,"_x12"); EXPECT_EQ(t[2].lexeme,"123"); }
TEST(Lexer, Empty) { EXPECT_EQ(Lexer(" \n").tokenize().size(),1u); }
TEST(Lexer, Invalid) { EXPECT_THROW(Lexer("@").tokenize(),std::runtime_error); }
