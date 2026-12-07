#include "zrud/parser.h"
#include <iostream>

namespace zrud {

Parser::Parser(std::vector<Token> toks) : tokens(std::move(toks)) {}

bool Parser::isAtEnd() const { return peek().type == TokenType::EndOfFile; }

Token Parser::peek() const { return tokens[current]; }

Token Parser::previous() const { return tokens[current - 1]; }

bool Parser::check(TokenType type) const {
    if (isAtEnd()) return false;
    return peek().type == type;
}

bool Parser::match(std::initializer_list<TokenType> types) {
    for (TokenType type : types) {
        if (check(type)) {
            advance();
            return true;
        }
    }
    return false;
}

Token Parser::consume(TokenType type, const std::string& message) {
    if (check(type)) return advance();
    throw std::runtime_error("Error parse: " + message + " pada baris " + std::to_string(peek().line));
}

Token Parser::advance() {
    if (!isAtEnd()) current++;
    return previous();
}

std::vector<StmtPtr> Parser::parse() {
    std::vector<StmtPtr> statements;
    while (!isAtEnd()) {
        statements.push_back(declaration());
    }
    return statements;
}

StmtPtr Parser::declaration() {
    try {
        if (match({TokenType::Fn})) return functionDeclaration();
        if (match({TokenType::Let, TokenType::Const})) return varDeclaration();
        return statement();
    } catch (const std::exception&) {
        synchronize();
        return nullptr;
    }
}

StmtPtr Parser::statement() {
    if (match({TokenType::Print})) return printStatement();
    if (match({TokenType::If})) return ifStatement();
    if (match({TokenType::While})) return whileStatement();
    if (match({TokenType::Return})) return returnStatement();
    if (match({TokenType::LeftBrace})) return blockStatement();
    return expressionStatement();
}

StmtPtr Parser::printStatement() {
    ExprPtr value = expression();
    consume(TokenType::Semicolon, "Harapkan ';' setelah nilai print");
    return std::make_shared<PrintStmt>(PrintStmt{value});
}

StmtPtr Parser::varDeclaration() {
    Token name = consume(TokenType::Identifier, "Harapkan nama variabel");
    TokenType type = TokenType::EndOfFile;
    if (match({TokenType::Colon})) {
        type = consume({TokenType::I8, TokenType::I16, TokenType::I32, TokenType::I64,
                        TokenType::U8, TokenType::U16, TokenType::U32, TokenType::U64,
                        TokenType::F32, TokenType::F64, TokenType::Bool, TokenType::String,
                        TokenType::Void}, "Harapkan tipe data").type;
    }
    ExprPtr initializer = nullptr;
    if (match({TokenType::Equal})) {
        initializer = expression();
    }
    consume(TokenType::Semicolon, "Harapkan ';' setelah deklarasi variabel");
    return std::make_shared<VarDecl>(VarDecl{name, type, initializer});
}

StmtPtr Parser::functionDeclaration() {
    Token name = consume(TokenType::Identifier, "Harapkan nama fungsi");
    consume(TokenType::LeftParen, "Harapkan '(' setelah nama fungsi");
    std::vector<Token> parameters;
    std::vector<TokenType> paramTypes;
    if (!check(TokenType::RightParen)) {
        do {
            Token param = consume(TokenType::Identifier, "Harapkan nama parameter");
            parameters.push_back(param);
            TokenType ptype = TokenType::EndOfFile;
            if (match({TokenType::Colon})) {
                ptype = consume({TokenType::I8, TokenType::I16, TokenType::I32, TokenType::I64,
                                 TokenType::U8, TokenType::U16, TokenType::U32, TokenType::U64,
                                 TokenType::F32, TokenType::F64, TokenType::Bool, TokenType::String,
                                 TokenType::Void}, "Harapkan tipe parameter").type;
            }
            paramTypes.push_back(ptype);
        } while (match({TokenType::Comma}));
    }
    consume(TokenType::RightParen, "Harapkan ')' setelah parameter");
    TokenType returnType = TokenType::Void;
    if (match({TokenType::ArrowRight})) {
        returnType = consume({TokenType::I8, TokenType::I16, TokenType::I32, TokenType::I64,
                              TokenType::U8, TokenType::U16, TokenType::U32, TokenType::U64,
                              TokenType::F32, TokenType::F64, TokenType::Bool, TokenType::String,
                              TokenType::Void}, "Harapkan tipe kembali").type;
    }
    consume(TokenType::LeftBrace, "Harapkan '{' sebelum body fungsi");
    std::vector<StmtPtr> body;
    while (!check(TokenType::RightBrace) && !isAtEnd()) {
        body.push_back(declaration());
    }
    consume(TokenType::RightBrace, "Harapkan '}' setelah body fungsi");
    return std::make_shared<FunctionStmt>(FunctionStmt{name, parameters, paramTypes, returnType, body});
}

StmtPtr Parser::blockStatement() {
    std::vector<StmtPtr> statements;
    while (!check(TokenType::RightBrace) && !isAtEnd()) {
        statements.push_back(declaration());
    }
    consume(TokenType::RightBrace, "Harapkan '}' setelah block");
    return std::make_shared<BlockStmt>(BlockStmt{statements});
}

StmtPtr Parser::ifStatement() {
    consume(TokenType::LeftParen, "Harapkan '(' setelah 'if'");
    ExprPtr condition = expression();
    consume(TokenType::RightParen, "Harapkan ')' setelah kondisi");
    StmtPtr thenBranch = statement();
    StmtPtr elseBranch = nullptr;
    if (match({TokenType::Else})) {
        elseBranch = statement();
    }
    return std::make_shared<IfStmt>(IfStmt{condition, thenBranch, elseBranch});
}

StmtPtr Parser::whileStatement() {
    consume(TokenType::LeftParen, "Harapkan '(' setelah 'while'");
    ExprPtr condition = expression();
    consume(TokenType::RightParen, "Harapkan ')' setelah kondisi");
    StmtPtr body = statement();
    return std::make_shared<WhileStmt>(WhileStmt{condition, body});
}

StmtPtr Parser::returnStatement() {
    Token keyword = previous();
    ExprPtr value = nullptr;
    if (!check(TokenType::Semicolon)) {
        value = expression();
    }
    consume(TokenType::Semicolon, "Harapkan ';' setelah nilai kembali");
    return std::make_shared<ReturnStmt>(ReturnStmt{keyword, value});
}

StmtPtr Parser::expressionStatement() {
    ExprPtr expr = expression();
    consume(TokenType::Semicolon, "Harapkan ';' setelah ekspresi");
    return std::make_shared<ExpressionStmt>(ExpressionStmt{expr});
}

ExprPtr Parser::expression() { return equality(); }

ExprPtr Parser::equality() {
    ExprPtr left = comparison();
    while (match({TokenType::BangEqual, TokenType::EqualEqual})) {
        Token op = previous();
        ExprPtr right = comparison();
        left = std::make_shared<Binary>(Binary{left, op, right});
    }
    return left;
}

ExprPtr Parser::comparison() {
    ExprPtr left = term();
    while (match({TokenType::Greater, TokenType::GreaterEqual, TokenType::Less, TokenType::LessEqual})) {
        Token op = previous();
        ExprPtr right = term();
        left = std::make_shared<Binary>(Binary{left, op, right});
    }
    return left;
}

ExprPtr Parser::term() {
    ExprPtr left = factor();
    while (match({TokenType::Plus, TokenType::Minus})) {
        Token op = previous();
        ExprPtr right = factor();
        left = std::make_shared<Binary>(Binary{left, op, right});
    }
    return left;
}

ExprPtr Parser::factor() {
    ExprPtr left = unary();
    while (match({TokenType::Star, TokenType::Slash, TokenType::Percent})) {
        Token op = previous();
        ExprPtr right = unary();
        left = std::make_shared<Binary>(Binary{left, op, right});
    }
    return left;
}

ExprPtr Parser::unary() {
    if (match({TokenType::Bang, TokenType::Minus})) {
        Token op = previous();
        ExprPtr right = unary();
        return std::make_shared<Unary>(Unary{op, right});
    }
    return primary();
}

ExprPtr Parser::primary() {
    if (match({TokenType::False})) return std::make_shared<Literal>(Literal{false});
    if (match({TokenType::True})) return std::make_shared<Literal>(Literal{true});
    if (match({TokenType::Integer})) {
        return std::make_shared<Literal>(Literal{std::stoll(previous().lexeme)});
    }
    if (match({TokenType::Float})) {
        return std::make_shared<Literal>(Literal{std::stod(previous().lexeme)});
    }
    if (match({TokenType::StringLiteral})) {
        return std::make_shared<Literal>(Literal{previous().lexeme});
    }
    if (match({TokenType::Identifier})) {
        return std::make_shared<Variable>(Variable{previous()});
    }
    if (match({TokenType::LeftParen})) {
        ExprPtr expr = expression();
        consume(TokenType::RightParen, "Harapkan ')' setelah ekspresi");
        return std::make_shared<Grouping>(Grouping{expr});
    }
    throw std::runtime_error("Harapkan ekspresi pada baris " + std::to_string(peek().line));
}

ExprPtr Parser::finishCall(ExprPtr callee) {
    std::vector<ExprPtr> arguments;
    if (!check(TokenType::RightParen)) {
        do {
            arguments.push_back(expression());
        } while (match({TokenType::Comma}));
    }
    Token paren = consume(TokenType::RightParen, "Harapkan ')' setelah argumen");
    return std::make_shared<Call>(Call{callee, paren, arguments});
}

void Parser::synchronize() {
    advance();
    while (!isAtEnd()) {
        if (previous().type == TokenType::Semicolon) return;
        switch (peek().type) {
            case TokenType::Fn:
            case TokenType::Let:
            case TokenType::Const:
            case TokenType::If:
            case TokenType::While:
            case TokenType::For:
            case TokenType::Print:
            case TokenType::Return:
                return;
            default: break;
        }
        advance();
    }
}

} // namespace zrud
