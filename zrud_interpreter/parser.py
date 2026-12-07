# Zrud Code Parser (Python)
# Dibuat oleh RHDev

from dataclasses import dataclass, field
from typing import List, Optional, Union, Any

@dataclass
class Expr:
    pass

@dataclass
class Binary(Expr):
    left: Expr
    op: str
    right: Expr

@dataclass
class Unary(Expr):
    op: str
    right: Expr

@dataclass
class Literal(Expr):
    value: Any

@dataclass
class Grouping(Expr):
    expression: Expr

@dataclass
class Variable(Expr):
    name: str

@dataclass
class Assign(Expr):
    name: str
    value: Expr

@dataclass
class Call(Expr):
    callee: Expr
    arguments: List[Expr] = field(default_factory=list)

@dataclass
class Stmt:
    pass

@dataclass
class ExpressionStmt(Stmt):
    expression: Expr

@dataclass
class PrintStmt(Stmt):
    expression: Expr

@dataclass
class VarDecl(Stmt):
    name: str
    type: Optional[str]
    initializer: Optional[Expr]

@dataclass
class FunctionStmt(Stmt):
    name: str
    parameters: List[str] = field(default_factory=list)
    param_types: List[Optional[str]] = field(default_factory=list)
    return_type: Optional[str] = None
    body: List[Stmt] = field(default_factory=list)

@dataclass
class BlockStmt(Stmt):
    statements: List[Stmt] = field(default_factory=list)

@dataclass
class IfStmt(Stmt):
    condition: Expr
    then_branch: Stmt
    else_branch: Optional[Stmt] = None

@dataclass
class WhileStmt(Stmt):
    condition: Expr
    body: Stmt

@dataclass
class ReturnStmt(Stmt):
    value: Optional[Expr] = None

class Parser:
    def __init__(self, tokens):
        self.tokens = tokens
        self.current = 0

    def peek(self):
        return self.tokens[self.current]

    def is_at_end(self):
        return self.peek().type == "EOF"

    def advance(self):
        if not self.is_at_end():
            self.current += 1
        return self.previous()

    def previous(self):
        return self.tokens[self.current - 1]

    def check(self, ttype):
        if self.is_at_end():
            return False
        return self.peek().type == ttype

    def match(self, types):
        for t in types:
            if self.check(t):
                self.advance()
                return True
        return False

    def consume(self, ttype, message):
        if self.check(ttype):
            return self.advance()
        raise SyntaxError(f"{message} pada baris {self.peek().line}")

    def parse(self):
        statements = []
        while not self.is_at_end():
            stmt = self.declaration()
            if stmt:
                statements.append(stmt)
        return statements

    def declaration(self):
        try:
            if self.match(["FN"]):
                return self.function_declaration()
            if self.match(["LET", "CONST"]):
                return self.var_declaration()
            return self.statement()
        except SyntaxError:
            self.synchronize()
            return None

    def statement(self):
        if self.match(["PRINT"]):
            return self.print_statement()
        if self.match(["IF"]):
            return self.if_statement()
        if self.match(["WHILE"]):
            return self.while_statement()
        if self.match(["RETURN"]):
            return self.return_statement()
        if self.match(["LBRACE"]):
            return self.block_statement()
        return self.expression_statement()

    def print_statement(self):
        value = self.expression()
        self.consume("SEMICOLON", "Harapkan ';' setelah print")
        return PrintStmt(value)

    def var_declaration(self):
        name_tok = self.consume("IDENT", "Harapkan nama variabel")
        type_ann = None
        if self.match(["COLON"]):
            type_tok = self.consume(["I8","I16","I32","I64","U8","U16","U32","U64","F32","F64","BOOL","STRING","VOID"], "Harapkan tipe data")
            type_ann = type_tok.lexeme
        initializer = None
        if self.match(["ASSIGN"]):
            initializer = self.expression()
        self.consume("SEMICOLON", "Harapkan ';' setelah deklarasi variabel")
        return VarDecl(name_tok.lexeme, type_ann, initializer)

    def function_declaration(self):
        name_tok = self.consume("IDENT", "Harapkan nama fungsi")
        self.consume("LPAREN", "Harapkan '(' setelah nama fungsi")
        params = []
        param_types = []
        if not self.check("RPAREN"):
            while True:
                param_tok = self.consume("IDENT", "Harapkan nama parameter")
                params.append(param_tok.lexeme)
                ptype = None
                if self.match(["COLON"]):
                    ptype_tok = self.consume(["I8","I16","I32","I64","U8","U16","U32","U64","F32","F64","BOOL","STRING","VOID"], "Harapkan tipe parameter")
                    ptype = ptype_tok.lexeme
                param_types.append(ptype)
                if not self.match(["COMMA"]):
                    break
        self.consume("RPAREN", "Harapkan ')' setelah parameter")
        return_type = None
        if self.match(["ARROW"]):
            rt_tok = self.consume(["I8","I16","I32","I64","U8","U16","U32","U64","F32","F64","BOOL","STRING","VOID"], "Harapkan tipe kembali")
            return_type = rt_tok.lexeme
        self.consume("LBRACE", "Harapkan '{' sebelum body fungsi")
        body = []
        while not self.check("RBRACE") and not self.is_at_end():
            stmt = self.declaration()
            if stmt:
                body.append(stmt)
        self.consume("RBRACE", "Harapkan '}' setelah body fungsi")
        return FunctionStmt(name_tok.lexeme, params, param_types, return_type, body)

    def block_statement(self):
        statements = []
        while not self.check("RBRACE") and not self.is_at_end():
            stmt = self.declaration()
            if stmt:
                statements.append(stmt)
        self.consume("RBRACE", "Harapkan '}' setelah block")
        return BlockStmt(statements)

    def if_statement(self):
        self.consume("LPAREN", "Harapkan '(' setelah if")
        condition = self.expression()
        self.consume("RPAREN", "Harapkan ')' setelah kondisi")
        then_branch = self.statement()
        else_branch = None
        if self.match(["ELSE"]):
            else_branch = self.statement()
        return IfStmt(condition, then_branch, else_branch)

    def while_statement(self):
        self.consume("LPAREN", "Harapkan '(' setelah while")
        condition = self.expression()
        self.consume("RPAREN", "Harapkan ')' setelah kondisi")
        body = self.statement()
        return WhileStmt(condition, body)

    def return_statement(self):
        keyword = self.previous()
        value = None
        if not self.check("SEMICOLON"):
            value = self.expression()
        self.consume("SEMICOLON", "Harapkan ';' setelah return")
        return ReturnStmt(value)

    def expression_statement(self):
        expr = self.expression()
        self.consume("SEMICOLON", "Harapkan ';' setelah ekspresi")
        return ExpressionStmt(expr)

    def expression(self):
        return self.equality()

    def equality(self):
        left = self.comparison()
        while self.match(["EQEQ", "NOTEQUAL"]):
            op = self.previous().lexeme
            right = self.comparison()
            left = Binary(left, op, right)
        return left

    def comparison(self):
        left = self.term()
        while self.match(["LT", "GT", "LESSEQ", "GREATEREQ"]):
            op = self.previous().lexeme
            right = self.term()
            left = Binary(left, op, right)
        return left

    def term(self):
        left = self.factor()
        while self.match(["PLUS", "MINUS"]):
            op = self.previous().lexeme
            right = self.factor()
            left = Binary(left, op, right)
        return left

    def factor(self):
        left = self.unary()
        while self.match(["STAR", "SLASH", "PERCENT"]):
            op = self.previous().lexeme
            right = self.unary()
            left = Binary(left, op, right)
        return left

    def unary(self):
        if self.match(["BANG", "MINUS"]):
            op = self.previous().lexeme
            right = self.unary()
            return Unary(op, right)
        return self.primary()

    def primary(self):
        if self.match(["TRUE"]):
            return Literal(True)
        if self.match(["FALSE"]):
            return Literal(False)
        if self.match(["NUMBER"]):
            val = self.previous().lexeme
            return Literal(float(val) if "." in val else int(val))
        if self.match(["STRING"]):
            return Literal(self.previous().lexeme[1:-1])
        if self.match(["IDENT"]):
            return Variable(self.previous().lexeme)
        if self.match(["LPAREN"]):
            expr = self.expression()
            self.consume("RPAREN", "Harapkan ')' setelah ekspresi")
            return Grouping(expr)
        raise SyntaxError(f"Harapkan ekspresi pada baris {self.peek().line}")

    def synchronize(self):
        self.advance()
        while not self.is_at_end():
            if self.previous().type == "SEMICOLON":
                return
            if self.peek().type in ["FN", "LET", "CONST", "IF", "WHILE", "FOR", "PRINT", "RETURN"]:
                return
            self.advance()
