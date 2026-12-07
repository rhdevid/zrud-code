#include "zrud/lexer.h"
#include <cctype>
#include <iostream>

namespace zrud {

Lexer::Lexer(std::string src) : source(std::move(src)) {}

bool Lexer::isAtEnd() const { return current >= source.size(); }

char Lexer::advance() { return source[current++]; }

char Lexer::peek() const { return isAtEnd() ? '\0' : source[current]; }

char Lexer::peekNext() const { return (current + 1 >= source.size()) ? '\0' : source[current + 1]; }

bool Lexer::match(char expected) {
    if (isAtEnd() || source[current] != expected) return false;
    current++;
    return true;
}

void Lexer::skipWhitespace() {
    for (;;) {
        char c = peek();
        switch (c) {
            case ' ': case '\r': case '\t': advance(); break;
            case '\n': line++; column = 1; advance(); break;
            case '/':
                if (peekNext() == '/') {
                    while (peek() != '\n' && !isAtEnd()) advance();
                } else {
                    return;
                }
                break;
            default: return;
        }
    }
}

void Lexer::scanToken() {
    char c = advance();
    switch (c) {
        case '(': addToken(TokenType::LeftParen); break;
        case ')': addToken(TokenType::RightParen); break;
        case '{': addToken(TokenType::LeftBrace); break;
        case '}': addToken(TokenType::RightBrace); break;
        case '[': addToken(TokenType::LeftBracket); break;
        case ']': addToken(TokenType::RightBracket); break;
        case ',': addToken(TokenType::Comma); break;
        case '.': addToken(TokenType::Dot); break;
        case ';': addToken(TokenType::Semicolon); break;
        case ':': addToken(match(':') ? TokenType::DoubleColon : TokenType::Colon); break;
        case '+': addToken(TokenType::Plus); break;
        case '-': addToken(match('>') ? TokenType::ArrowRight : TokenType::Minus); break;
        case '*': addToken(TokenType::Star); break;
        case '/': addToken(TokenType::Slash); break;
        case '%': addToken(TokenType::Percent); break;
        case '!': addToken(match('=') ? TokenType::BangEqual : TokenType::Bang); break;
        case '=': addToken(match('=') ? TokenType::EqualEqual : TokenType::Equal); break;
        case '<': addToken(match('=') ? TokenType::LessEqual : TokenType::Less); break;
        case '>': addToken(match('=') ? TokenType::GreaterEqual : TokenType::Greater); break;
        case '&': addToken(TokenType::Ampersand); break;
        case '|': addToken(TokenType::Pipe); break;
        case '^': addToken(TokenType::Caret); break;
        case '~': addToken(TokenType::Tilde); break;
        case '?': addToken(TokenType::Question); break;
        case '"': string(); break;
        default:
            if (isDigit(c)) {
                number();
            } else if (isAlpha(c)) {
                identifier();
            } else {
                tokens.push_back(errorToken("Karakter tidak dikenal: " + std::string(1, c)));
            }
    }
}

void Lexer::identifier() {
    while (isAlphaNumeric(peek())) advance();
    std::string text = source.substr(start, current - start);
    TokenType type = checkKeyword(text);
    addToken(type);
}

void Lexer::number() {
    while (isDigit(peek())) advance();
    if (peek() == '.' && isDigit(peekNext())) {
        advance();
        while (isDigit(peek())) advance();
        addToken(TokenType::Float);
    } else {
        addToken(TokenType::Integer);
    }
}

void Lexer::string() {
    while (peek() != '"' && !isAtEnd()) {
        if (peek() == '\n') line++;
        advance();
    }
    if (isAtEnd()) {
        addToken(errorToken("String tidak ditutup"));
        return;
    }
    advance();
    std::string value = source.substr(start + 1, current - start - 2);
    addToken(TokenType::StringLiteral);
}

Token Lexer::makeToken(TokenType type) {
    return {type, source.substr(start, current - start), line, column};
}

Token Lexer::errorToken(const std::string& message) {
    return {TokenType::Error, message, line, column};
}

bool Lexer::isAlpha(char c) const { return std::isalpha(c) || c == '_'; }
bool Lexer::isDigit(char c) const { return std::isdigit(c); }
bool Lexer::isAlphaNumeric(char c) const { return isAlpha(c) || isDigit(c); }

TokenType Lexer::checkKeyword(const std::string& text) {
    if (text == "let") return TokenType::Let;
    if (text == "const") return TokenType::Const;
    if (text == "fn") return TokenType::Fn;
    if (text == "return") return TokenType::Return;
    if (text == "if") return TokenType::If;
    if (text == "else") return TokenType::Else;
    if (text == "while") return TokenType::While;
    if (text == "for") return TokenType::For;
    if (text == "match") return TokenType::Match;
    if (text == "interface") return TokenType::Interface;
    if (text == "impl") return TokenType::Impl;
    if (text == "async") return TokenType::Async;
    if (text == "await") return TokenType::Await;
    if (text == "true") return TokenType::True;
    if (text == "false") return TokenType::False;
    if (text == "void") return TokenType::Void;
    if (text == "i8") return TokenType::I8;
    if (text == "i16") return TokenType::I16;
    if (text == "i32") return TokenType::I32;
    if (text == "i64") return TokenType::I64;
    if (text == "u8") return TokenType::U8;
    if (text == "u16") return TokenType::U16;
    if (text == "u32") return TokenType::U32;
    if (text == "u64") return TokenType::U64;
    if (text == "f32") return TokenType::F32;
    if (text == "f64") return TokenType::F64;
    if (text == "bool") return TokenType::Bool;
    if (text == "string") return TokenType::String;
    return TokenType::Identifier;
}

std::vector<Token> Lexer::scanTokens() {
    while (!isAtEnd()) {
        start = current;
        scanToken();
    }
    tokens.push_back({TokenType::EndOfFile, "", line, column});
    return tokens;
}

} // namespace zrud
