#pragma once

#include "zrud/parser.h"
#include <string>
#include <ostream>

namespace zrud {

class CodeGen {
public:
    explicit CodeGen(std::ostream& out);
    void generate(const std::vector<StmtPtr>& statements);

private:
    std::ostream& out;
    int labelCounter = 0;

    std::string newLabel();
    void emit(const std::string& line);
    void genStmt(const StmtPtr& stmt);
    void genExpr(const ExprPtr& expr);
    void genBinary(const Binary& b);
    void genUnary(const Unary& u);
    std::string cType(TokenType t);
};

} // namespace zrud
