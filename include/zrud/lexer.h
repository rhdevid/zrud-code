#pragma once

#include <string>
#include <vector>
#include <variant>
#include <optional>

namespace zrud {

enum class TokenType {
    // Keywords
    Let, Const, Fn, Return, If, Else, While, For, Match,
    Interface, Impl, Async, Await, True, False, Void,
    // Types
    I8, I16, I32, I64, U8, U16, U32, U64, F32, F64, Bool, String,
    // Identifiers & literals
    Identifier, Integer, Float, StringLiteral,
    // Symbols
    LeftParen, RightParen, LeftBrace, RightBrace,
    LeftBracket, RightBracket, Comma, Dot, Semicolon, Colon,
    Arrow, Equal, Plus, Minus, Star, Slash, Percent,
    Bang, BangEqual, EqualEqual, Greater, GreaterEqual,
    Less, LessEqual, Ampersand, Pipe, Caret, Tilde,
    Question, ArrowRight, DoubleColon,
    // End of file
    EndOfFile, Error
};

struct Token {
    TokenType type;
    std::string lexeme;
    int line;
    int column;
};

class Lexer {
public:
    explicit Lexer(std::string source);
    std::vector<Token> scanTokens();

private:
    std::string source;
    std::vector<Token> tokens;
    size_t start = 0;
    size_t current = 0;
    int line = 1;
    int column = 1;

    bool isAtEnd() const;
    char advance();
    char peek() const;
    char peekNext() const;
    bool match(char expected);
    void skipWhitespace();
    void scanToken();
    void identifier();
    void number();
    void string();
    Token makeToken(TokenType type);
    Token errorToken(const std::string& message);
    bool isAlpha(char c) const;
    bool isDigit(char c) const;
    bool isAlphaNumeric(char c) const;
    TokenType checkKeyword(const std::string& text);
};

} // namespace zrud
