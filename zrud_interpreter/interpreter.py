# Zrud Code Interpreter (Python)
# Reference executor for Zrud Code AST
# Created by RHDev

from dataclasses import dataclass
from typing import Any, Dict, List, Callable
from .lexer import Token
from .parser import (
    Stmt, Expr, BlockStmt, ExpressionStmt, PrintStmt, VarDecl,
    FunctionStmt, IfStmt, WhileStmt, ReturnStmt,
    Binary, Unary, Literal, Variable, Assign, Call, Grouping
)


class ZrudReturn(Exception):
    def __init__(self, value: Any):
        self.value = value


class ZrudRuntimeError(Exception):
    pass


@dataclass
class ZrudFunction:
    declaration: FunctionStmt
    closure: Dict[str, Any]

    def call(self, interpreter: "Interpreter", arguments: List[Any]) -> Any:
        environment: Dict[str, Any] = dict(self.closure)
        for param, arg in zip(self.declaration.parameters, arguments):
            environment[param] = arg
        try:
            interpreter.execute_block(self.declaration.body, environment)
        except ZrudReturn as ret:
            return ret.value
        return None


class Interpreter:
    def __init__(self):
        self.globals: Dict[str, Any] = {}
        self.locals: Dict[str, Any] = self.globals

    # ------------------------------------------------------------------
    # Entry point
    # ------------------------------------------------------------------
    def interpret(self, statements: List[Stmt]) -> None:
        try:
            for statement in statements:
                self.execute(statement)
            # Auto-invoke main() if defined (systems language convention)
            if "main" in self.locals:
                main_fn = self.locals["main"]
                if isinstance(main_fn, ZrudFunction):
                    main_fn.call(self, [])
        except ZrudRuntimeError as err:
            print(f"Runtime error: {err}")

    # ------------------------------------------------------------------
    # Statement execution
    # ------------------------------------------------------------------
    def execute(self, stmt: Stmt) -> None:
        if isinstance(stmt, BlockStmt):
            self.execute_block(stmt.statements, dict(self.locals))
        elif isinstance(stmt, ExpressionStmt):
            self.evaluate(stmt.expression)
        elif isinstance(stmt, PrintStmt):
            value = self.evaluate(stmt.expression)
            print(self.stringify(value))
        elif isinstance(stmt, VarDecl):
            value = None
            if stmt.initializer is not None:
                value = self.evaluate(stmt.initializer)
            self.locals[stmt.name] = value
        elif isinstance(stmt, FunctionStmt):
            fn = ZrudFunction(stmt, self.locals)
            self.locals[stmt.name] = fn
        elif isinstance(stmt, IfStmt):
            if self.is_truthy(self.evaluate(stmt.condition)):
                self.execute(stmt.then_branch)
            elif stmt.else_branch is not None:
                self.execute(stmt.else_branch)
        elif isinstance(stmt, WhileStmt):
            while self.is_truthy(self.evaluate(stmt.condition)):
                self.execute(stmt.body)
        elif isinstance(stmt, ReturnStmt):
            value = None
            if stmt.value is not None:
                value = self.evaluate(stmt.value)
            raise ZrudReturn(value)

    def execute_block(self, statements: List[Stmt], environment: Dict[str, Any]) -> None:
        previous = self.locals
        self.locals = environment
        try:
            for statement in statements:
                self.execute(statement)
        finally:
            self.locals = previous

    # ------------------------------------------------------------------
    # Expression evaluation
    # ------------------------------------------------------------------
    def evaluate(self, expr: Expr) -> Any:
        if isinstance(expr, Literal):
            return expr.value
        elif isinstance(expr, Variable):
            return self.lookup_variable(expr.name)
        elif isinstance(expr, Assign):
            value = self.evaluate(expr.value)
            self.locals[expr.name] = value
            return value
        elif isinstance(expr, Binary):
            return self.eval_binary(expr)
        elif isinstance(expr, Unary):
            return self.eval_unary(expr)
        elif isinstance(expr, Grouping):
            return self.evaluate(expr.expression)
        elif isinstance(expr, Call):
            return self.eval_call(expr)
        raise ZrudRuntimeError(f"Unknown expression type: {type(expr).__name__}")

    def lookup_variable(self, name: str) -> Any:
        if name in self.locals:
            return self.locals[name]
        raise ZrudRuntimeError(f"Undefined variable: {name}")

    def eval_binary(self, expr: Binary) -> Any:
        left = self.evaluate(expr.left)
        right = self.evaluate(expr.right)
        op = expr.op

        if op == "PLUS":
            if isinstance(left, (int, float)) and isinstance(right, (int, float)):
                return left + right
            if isinstance(left, str) or isinstance(right, str):
                return str(left) + str(right)
            raise ZrudRuntimeError("Operands must be numbers or strings")
        if op == "MINUS":
            self._check_numbers(op, left, right)
            return left - right
        if op == "STAR":
            self._check_numbers(op, left, right)
            return left * right
        if op == "SLASH":
            self._check_numbers(op, left, right)
            if right == 0:
                raise ZrudRuntimeError("Division by zero")
            return left / right
        if op == "PERCENT":
            self._check_numbers(op, left, right)
            return left % right
        if op == "EQEQ":
            return left == right
        if op == "NOTEQUAL":
            return left != right
        if op == "LT":
            self._check_numbers(op, left, right)
            return left < right
        if op == "GT":
            self._check_numbers(op, left, right)
            return left > right
        if op == "LESSEQ":
            self._check_numbers(op, left, right)
            return left <= right
        if op == "GREATEREQ":
            self._check_numbers(op, left, right)
            return left >= right
        raise ZrudRuntimeError(f"Unknown binary operator: {op}")

    def _check_numbers(self, op: str, left: Any, right: Any) -> None:
        if not isinstance(left, (int, float)) or not isinstance(right, (int, float)):
            raise ZrudRuntimeError(f"Operands for '{op}' must be numbers")

    def eval_unary(self, expr: Unary) -> Any:
        right = self.evaluate(expr.right)
        if expr.op == "MINUS":
            if not isinstance(right, (int, float)):
                raise ZrudRuntimeError("Operand for '-' must be a number")
            return -right
        if expr.op == "BANG":
            return not self.is_truthy(right)
        raise ZrudRuntimeError(f"Unknown unary operator: {expr.op}")

    def eval_call(self, expr: Call) -> Any:
        callee = self.evaluate(expr.callee)
        arguments = [self.evaluate(arg) for arg in expr.arguments]

        if isinstance(callee, ZrudFunction):
            return callee.call(self, arguments)
        if callable(callee):
            return callee(*arguments)
        raise ZrudRuntimeError("Can only call functions")

    # ------------------------------------------------------------------
    # Helpers
    # ------------------------------------------------------------------
    @staticmethod
    def is_truthy(value: Any) -> bool:
        if value is None:
            return False
        if isinstance(value, bool):
            return value
        return True

    @staticmethod
    def stringify(value: Any) -> str:
        if value is None:
            return "nil"
        if isinstance(value, bool):
            return "true" if value else "false"
        if isinstance(value, float) and value == int(value):
            return str(int(value))
        return str(value)


# Built-in functions exposed to Zrud Code programs
BUILTINS: Dict[str, Callable] = {
    "print": lambda *args: print(" ".join(Interpreter.stringify(a) for a in args)),
}
