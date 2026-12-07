#pragma once

#include "zrud/lexer.h"
#include <memory>
#include <vector>
#include <string>
#include <variant>

namespace zrud {

struct Expr;
struct Stmt;

using ExprPtr = std::shared_ptr<Expr>;
using StmtPtr = std::shared_ptr<Stmt>;

struct Expr {
    virtual ~Expr() = default;
};

struct Binary : Expr {
    ExprPtr left;
    Token op;
    ExprPtr right;
};

struct Unary : Expr {
    Token op;
    ExprPtr right;
};

struct Literal : Expr {
    std::variant<int64_t, double, bool, std::string> value;
};

struct Grouping : Expr {
    ExprPtr expression;
};

struct Variable : Expr {
    Token name;
};

struct Assign : Expr {
    Token name;
    ExprPtr value;
};

struct Call : Expr {
    ExprPtr callee;
    Token paren;
    std::vector<ExprPtr> arguments;
};

struct Stmt {
    virtual ~Stmt() = default;
};

struct ExpressionStmt : Stmt {
    ExprPtr expression;
};

struct PrintStmt : Stmt {
    ExprPtr expression;
};

struct VarDecl : Stmt {
    Token name;
    TokenType type;
    ExprPtr initializer;
};

struct FunctionStmt : Stmt {
    Token name;
    std::vector<Token> parameters;
    std::vector<TokenType> paramTypes;
    TokenType returnType;
    std::vector<StmtPtr> body;
};

struct BlockStmt : Stmt {
    std::vector<StmtPtr> statements;
};

struct IfStmt : Stmt {
    ExprPtr condition;
    StmtPtr thenBranch;
    StmtPtr elseBranch;
};

struct WhileStmt : Stmt {
    ExprPtr condition;
    StmtPtr body;
};

struct ReturnStmt : Stmt {
    Token keyword;
    ExprPtr value;
};

class Parser {
public:
    explicit Parser(std::vector<Token> tokens);
    std::vector<StmtPtr> parse();

private:
    std::vector<Token> tokens;
    size_t current = 0;

    bool isAtEnd() const;
    Token peek() const;
    Token previous() const;
    bool check(TokenType type) const;
    bool match(std::initializer_list<TokenType> types);
    Token consume(TokenType type, const std::string& message);
    Token advance();

    std::vector<StmtPtr> declaration();
    StmtPtr statement();
    StmtPtr printStatement();
    StmtPtr varDeclaration();
    StmtPtr functionDeclaration();
    StmtPtr blockStatement();
    StmtPtr ifStatement();
    StmtPtr whileStatement();
    StmtPtr returnStatement();
    StmtPtr expressionStatement();

    ExprPtr expression();
    ExprPtr equality();
    ExprPtr comparison();
    ExprPtr term();
    ExprPtr factor();
    ExprPtr unary();
    ExprPtr primary();
    ExprPtr finishCall(ExprPtr callee);

    void synchronize();
};

} // namespace zrud
