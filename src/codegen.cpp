#include "zrud/codegen.h"
#include <iostream>

namespace zrud {

CodeGen::CodeGen(std::ostream& o) : out(o) {}

std::string CodeGen::newLabel() {
    return "L" + std::to_string(labelCounter++);
}

void CodeGen::emit(const std::string& line) {
    out << line << "\n";
}

std::string CodeGen::cType(TokenType t) {
    switch (t) {
        case TokenType::I8: return "int8_t";
        case TokenType::I16: return "int16_t";
        case TokenType::I32: return "int32_t";
        case TokenType::I64: return "int64_t";
        case TokenType::U8: return "uint8_t";
        case TokenType::U16: return "uint16_t";
        case TokenType::U32: return "uint32_t";
        case TokenType::U64: return "uint64_t";
        case TokenType::F32: return "float";
        case TokenType::F64: return "double";
        case TokenType::Bool: return "bool";
        case TokenType::String: return "std::string";
        case TokenType::Void: return "void";
        default: return "auto";
    }
}

void CodeGen::genExpr(const ExprPtr& expr) {
    if (auto b = std::dynamic_pointer_cast<Binary>(expr)) {
        genBinary(*b);
    } else if (auto u = std::dynamic_pointer_cast<Unary>(expr)) {
        genUnary(*u);
    } else if (auto l = std::dynamic_pointer_cast<Literal>(expr)) {
        std::visit([this](auto&& v) {
            using T = std::decay_t<decltype(v)>;
            if constexpr (std::is_same_v<T, std::string>) {
                out << "\"" << v << "\"";
            } else if constexpr (std::is_same_v<T, bool>) {
                out << (v ? "true" : "false");
            } else {
                out << v;
            }
        }, l->value);
    } else if (auto g = std::dynamic_pointer_cast<Grouping>(expr)) {
        out << "(";
        genExpr(g->expression);
        out << ")";
    } else if (auto v = std::dynamic_pointer_cast<Variable>(expr)) {
        out << v->name.lexeme;
    } else if (auto c = std::dynamic_pointer_cast<Call>(expr)) {
        genExpr(c->callee);
        out << "(";
        for (size_t i = 0; i < c->arguments.size(); i++) {
            if (i > 0) out << ", ";
            genExpr(c->arguments[i]);
        }
        out << ")";
    } else {
        out << "/* ekspresi tidak dikenal */";
    }
}

void CodeGen::genBinary(const Binary& b) {
    genExpr(b.left);
    out << " ";
    switch (b.op.type) {
        case TokenType::Plus: out << "+"; break;
        case TokenType::Minus: out << "-"; break;
        case TokenType::Star: out << "*"; break;
        case TokenType::Slash: out << "/"; break;
        case TokenType::Percent: out << "%"; break;
        case TokenType::EqualEqual: out << "=="; break;
        case TokenType::BangEqual: out << "!="; break;
        case TokenType::Greater: out << ">"; break;
        case TokenType::GreaterEqual: out << ">="; break;
        case TokenType::Less: out << "<"; break;
        case TokenType::LessEqual: out << "<="; break;
        case TokenType::Ampersand: out << "&"; break;
        case TokenType::Pipe: out << "|"; break;
        case TokenType::Caret: out << "^"; break;
        default: out << "?";
    }
    out << " ";
    genExpr(b.right);
}

void CodeGen::genUnary(const Unary& u) {
    switch (u.op.type) {
        case TokenType::Minus: out << "-"; break;
        case TokenType::Bang: out << "!"; break;
        default: out << "?";
    }
    genExpr(u.right);
}

void CodeGen::genStmt(const StmtPtr& stmt) {
    if (auto e = std::dynamic_pointer_cast<ExpressionStmt>(stmt)) {
        genExpr(e->expression);
        out << ";\n";
    } else if (auto p = std::dynamic_pointer_cast<PrintStmt>(stmt)) {
        out << "std::cout << ";
        genExpr(p->expression);
        out << " << std::endl;\n";
    } else if (auto v = std::dynamic_pointer_cast<VarDecl>(stmt)) {
        out << cType(v->type) << " " << v->name.lexeme;
        if (v->initializer) {
            out << " = ";
            genExpr(v->initializer);
        }
        out << ";\n";
    } else if (auto f = std::dynamic_pointer_cast<FunctionStmt>(stmt)) {
        out << cType(f->returnType) << " " << f->name.lexeme << "(";
        for (size_t i = 0; i < f->parameters.size(); i++) {
            if (i > 0) out << ", ";
            out << cType(f->paramTypes[i]) << " " << f->parameters[i].lexeme;
        }
        out << ") {\n";
        for (auto& s : f->body) genStmt(s);
        out << "}\n";
    } else if (auto b = std::dynamic_pointer_cast<BlockStmt>(stmt)) {
        out << "{\n";
        for (auto& s : b->statements) genStmt(s);
        out << "}\n";
    } else if (auto i = std::dynamic_pointer_cast<IfStmt>(stmt)) {
        out << "if (";
        genExpr(i->condition);
        out << ") ";
        genStmt(i->thenBranch);
        if (i->elseBranch) {
            out << " else ";
            genStmt(i->elseBranch);
        }
        out << "\n";
    } else if (auto w = std::dynamic_pointer_cast<WhileStmt>(stmt)) {
        out << "while (";
        genExpr(w->condition);
        out << ") ";
        genStmt(w->body);
        out << "\n";
    } else if (auto r = std::dynamic_pointer_cast<ReturnStmt>(stmt)) {
        out << "return";
        if (r->value) {
            out << " ";
            genExpr(r->value);
        }
        out << ";\n";
    } else {
        out << "/* statement tidak dikenal */\n";
    }
}

void CodeGen::generate(const std::vector<StmtPtr>& statements) {
    emit("#include <iostream>");
    emit("#include <string>");
    emit("#include <cstdint>");
    emit("using namespace std;");
    emit("");
    for (auto& stmt : statements) {
        genStmt(stmt);
    }
}

} // namespace zrud
