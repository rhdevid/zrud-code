# Zrud Code

A statically-typed, compiled systems programming language designed for speed, safety, and systems-level control. Zrud Code blends the ergonomics of JavaScript with the rigor of Rust, and the explicit typing discipline of TypeScript — targeting native machine code for web backends, game engines, desktop applications, and operating systems.

## Design Philosophy

Zrud Code is built for developers who want:

- **Native performance** — compiles directly to machine code (x86_64 / ARM64), no garbage collector, no runtime overhead.
- **Strict static typing** — explicit type annotations on function parameters, return types, and interface properties. No implicit coercion.
- **Systems programming** — direct memory access, raw pointers (`*u8`, `*void`), and inline syscalls via `@syscall(...)` and `@emit_bytes(...)`.
- **Modern syntax** — `let`/`const`, `fn`, `->`, `match`, `impl`, `interface`, `async`/`await`.

## File Extensions

| Extension | Purpose |
|-----------|---------|
| `.zrud` | Primary source file |
| `.zd` | Alias for source file |

## Syntax Overview

### Variables

```zrud
const name: string = "Zrud";      // immutable
let age: i32 = 5;                 // mutable
let active: bool = true;
let pi: f64 = 3.14;
```

### Functions

```zrud
fn add(a: i32, b: i32) -> i32 {
    return a + b;
}

fn greet(name: string) -> void {
    print("Hello, " + name);
}
```

### Control Flow

```zrud
if condition {
    // block
} else if condition2 {
    // block
} else {
    // block
}

while condition {
    // block
}

for i in 0..10 {
    // block
}

match value {
    1 => { print("one"); }
    2 => { print("two"); }
    _   => { print("other"); }
}
```

### Interfaces and Implementations

```zrud
interface Drawable {
    fn draw() -> void;
}

impl Drawable for Box {
    fn draw() -> void {
        print("draw box");
    }
}
```

### Async / Await

```zrud
async fn fetchData() -> string {
    // ...
}

let data: string = await fetchData();
```

### Low-Level System Access

```zrud
@syscall(write, 1, buffer, length)
@emit_bytes(0x48, 0xB8)  // mov rax, imm64

let ptr: *u8 = address;
```

## Project Structure

```
zrud-code/
├── README.md                 # This file
├── SPEC.md                   # Full language specification
├── CMakeLists.txt            # Build system (CMake)
├── include/
│   └── zrud/
│       ├── lexer.h           # Lexer interface
│       ├── parser.h          # Parser interface
│       └── codegen.h         # Code generator interface
├── src/
│   ├── main.cpp              # zrudc compiler driver
│   ├── lexer.cpp             # Tokenizer implementation
│   ├── parser.cpp            # AST builder implementation
│   └── codegen.cpp           # Machine code emitter
├── examples/
│   ├── hello.zrud            # Hello world
│   └── fibonacci.zrud        # Fibonacci example
├── stdlib/                   # Standard library (Zrud source)
├── tests/                    # Compiler test suite
└── zrud_interpreter/         # Python reference interpreter
```

## Build

```bash
mkdir build && cd build
cmake ..
make
./zrudc program.zrud -o program
./program
```

## Roadmap

- **Phase 1: Seed Compiler** (`zrudc-stage0`) — C++ bootstrap compiler that emits raw x86_64 machine code and ELF binaries without an external linker.
- **Phase 2: Self-Hosting** (`zrudc-selfhost`) — Entire compiler rewritten in `.zrud`/`.zd`, compiled by the seed compiler, then self-compiling. All C++/ASM removed.

## License

MIT

---

Created by RHDev
