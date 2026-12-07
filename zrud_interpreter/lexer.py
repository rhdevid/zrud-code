# Zrud Code Lexer (Python)
# Dibuat oleh RHDev

import re
from dataclasses import dataclass
from typing import List, Optional

@dataclass
class Token:
    type: str
    lexeme: str
    line: int
    column: int

KEYWORDS = {
    "let": "LET", "const": "CONST", "fn": "FN", "return": "RETURN",
    "if": "IF", "else": "ELSE", "while": "WHILE", "for": "FOR",
    "match": "MATCH", "interface": "INTERFACE", "impl": "IMPL",
    "async": "ASYNC", "await": "AWAIT", "true": "TRUE", "false": "FALSE",
    "void": "VOID", "print": "PRINT",
    "i8": "I8", "i16": "I16", "i32": "I32", "i64": "I64",
    "u8": "U8", "u16": "U16", "u32": "U32", "u64": "U64",
    "f32": "F32", "f64": "F64", "bool": "BOOL", "string": "STRING",
}

TOKEN_SPEC = [
    ("WHITESPACE", r"[ \t\r]+"),
    ("NEWLINE", r"\n"),
    ("COMMENT", r"//[^\n]*"),
    ("NUMBER", r"\d+(\.\d+)?"),
    ("STRING", r'"(?:\\.|[^"\\])*"'),
    ("IDENT", r"[A-Za-z_][A-Za-z0-9_]*"),
    ("ARROW", r"->"),
    ("EQEQ", r"=="),
    ("NOTEQUAL", r"!="),
    ("LESSEQ", r"<="),
    ("GREATEREQ", r">="),
    ("LARROW", r"<="),
    ("RARROW", r">="),
    ("ASSIGN", r"="),
    ("PLUS", r"\+"),
    ("MINUS", r"-"),
    ("STAR", r"\*"),
    ("SLASH", r"/"),
    ("PERCENT", r"%"),
    ("LPAREN", r"\("),
    ("RPAREN", r"\)"),
    ("LBRACE", r"\{"),
    ("RBRACE", r"\}"),
    ("LBRACKET", r"\["),
    ("RBRACKET", r"\]"),
    ("COMMA", r","),
    ("DOT", r"\."),
    ("COLON", r":"),
    ("SEMICOLON", r";"),
    ("BANG", r"!"),
    ("LT", r"<"),
    ("GT", r">"),
    ("AMPERSAND", r"&"),
    ("PIPE", r"\|"),
    ("CARET", r"\^"),
    ("TILDE", r"~"),
    ("QUESTION", r"\?"),
    ("MISMATCH", r"."),
]

TOKEN_REGEX = "|".join(f"(?P<{name}>{pattern})" for name, pattern in TOKEN_SPEC)

class Lexer:
    def __init__(self, source: str):
        self.source = source
        self.tokens: List[Token] = []
        self.line = 1
        self.column = 1

    def tokenize(self) -> List[Token]:
        for mo in re.finditer(TOKEN_REGEX, self.source):
            kind = mo.lastgroup
            value = mo.group()
            start_col = self.column

            if kind == "NEWLINE":
                self.line += 1
                self.column = 1
                continue
            elif kind == "WHITESPACE":
                self.column += len(value)
                continue
            elif kind == "COMMENT":
                self.column += len(value)
                continue
            elif kind == "IDENT":
                kind = KEYWORDS.get(value, "IDENT")
            elif kind == "MISMATCH":
                raise SyntaxError(f"Karakter tidak dikenal: {value!r} baris {self.line}")

            self.tokens.append(Token(kind, value, self.line, start_col))
            self.column += len(value)

        self.tokens.append(Token("EOF", "", self.line, self.column))
        return self.tokens
