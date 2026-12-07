# Zrud Code Interpreter CLI
# Usage: python3 -m zrud_interpreter <file.zrud>
# Created by RHDev

import sys
from .lexer import Lexer
from .parser import Parser
from .interpreter import Interpreter, BUILTINS


def main() -> None:
    if len(sys.argv) < 2:
        print("Usage: python3 -m zrud_interpreter <file.zrud>")
        sys.exit(1)

    path = sys.argv[1]
    try:
        with open(path, "r", encoding="utf-8") as f:
            source = f.read()
    except FileNotFoundError:
        print(f"Error: file not found: {path}")
        sys.exit(1)

    lexer = Lexer(source)
    tokens = lexer.tokenize()

    parser = Parser(tokens)
    statements = parser.parse()

    interpreter = Interpreter()
    interpreter.locals.update(BUILTINS)
    interpreter.interpret(statements)


if __name__ == "__main__":
    main()
