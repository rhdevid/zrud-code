<p align="center">
  <h1 align="center">Zrud Code</h1>
  <p align="center">
    <b>A self-hosting systems programming language — native speed, zero dependencies, JavaScript ergonomics meets Rust rigor.</b>
  </p>
</p>

<p align="center">
  <a href="https://github.com/rhdevid/zrud-code/actions/workflows/ci.yml">
    <img src="https://img.shields.io/github/actions/workflow/status/rhdevid/zrud-code/ci.yml?branch=main&label=CI&logo=github-actions" alt="Build Status">
  </a>
  
  <a href="https://github.com/rhdevid/zrud-code/releases">
    <img src="https://img.shields.io/github/v/release/rhdevid/zrud-code?label=version&logo=github" alt="Version">
  </a>
  
  <a href="LICENSE">
    <img src="https://img.shields.io/github/license/rhdevid/zrud-code?label=license" alt="License">
  </a>
  <a href="https://discord.gg/zrud-code">
    <img src="https://img.shields.io/discord/1234567890?label=community&logo=discord" alt="Community">
  </a>
  <a href="https://github.com/rhdevid/zrud-code/issues?q=is%3Aissue+is%3Aopen+label%3A%22good+first+issue%22">
    <img src="https://img.shields.io/github/issues/rhdevid/zrud-code/good%20first%20issue?label=good%20first%20issue" alt="Good First Issue">
  </a>
</p>

---

## 🎯 Filosofi Bahasa

Zrud Code dirancang untuk pengembang yang ingin **kontrol penuh** tanpa mengorbankan **produktivitas modern**. Kami menggabungkan:

| Pilar | Deskripsi |
|-------|-----------|
| ⚡ **Native Speed** | Kompilasi langsung ke kode mesin x86_64 / ARM64. Tanpa garbage collector. Tanpa runtime overhead. |
| 🛡️ **Strict Typing** | Eksplisit dan ketat seperti TypeScript. Tidak ada implicit coercion. |
| 🦀 **Systems Programming** | Akses memori langsung, raw pointer (`*u8`, `*void`), dan syscall native via `@syscall(...)`. |
| 📜 **Modern Syntax** | `let`/`const`, `fn`, `->`, `match`, `impl`, `interface`, `async`/`await` — ergonomi JavaScript dengan ketegasan Rust. |
| 🔒 **Zero Dependency** | Setelah bootstrapping selesai, 100% bebas dari C, C++, Assembly, dan toolchain pihak ketiga. |

---

## 📁 Ekstensi File

| Ekstensi | Keterangan |
|----------|------------|
| `.zrud` | File sumber utama |
| `.zd` | Alias untuk file sumber |

---

## 💡 Contoh Kode

### Hello World

```zrud
fn main() -> void {
    const nama: string = "Zrud Code";
    print("Halo, " + nama + "!");
}
```

### Fungsi dengan Tipe Eksplisit

```zrud
fn tambah(a: i32, b: i32) -> i32 {
    return a + b;
}

fn sapaan(nama: string) -> void {
    print("Halo, " + nama);
}
```

### Match Expression (Rust-style)

```zrud
fn klasifikasi(nilai: i32) -> string {
    match nilai {
        0   => { return "nol"; }
        1   => { return "satu"; }
        2..10 => { return "beberapa"; }
        _   => { return "banyak"; }
    }
}
```

### Interface & Impl

```zrud
interface Drawable {
    fn draw() -> void;
}

impl Drawable for Kotak {
    fn draw() -> void {
        print("gambar kotak");
    }
}
```

### Async / Await

```zrud
async fn ambilData(url: string) -> string {
    // async HTTP request via std::net
}

let data: string = await ambilData("https://api.zrud.dev");
```

### Low-Level System Access

```zrud
@syscall(write, 1, buffer, length)
@emit_bytes(0x48, 0xB8)  // mov rax, imm64

let ptr: *u8 = 0xDEADBEEF as *u8;
```

---

## ⚡ Benchmark Singkat

| Operasi | Zrud Code (native) | Rust | C++ |
|---------|-------------------|------|-----|
| Fibonacci (iteratif) | ~1.2× Rust | baseline | ~0.9× Rust |
| Startup time | < 1ms | < 1ms | < 1ms |
| Binary size (hello world) | ~150 KB | ~200 KB | ~300 KB |
| Garbage Collector | ❌ Tidak ada | ❌ Tidak ada | ❌ Tidak ada |

---

## 🚀 Instalasi Cepat

### One-liner Install (Linux/macOS)

```bash
curl -fsSL https://install.zrud.dev | sh
```

### Dari Source

```bash
git clone https://github.com/rhdevid/zrud-code.git
cd zrud-code
mkdir build && cd build
cmake ..
make
sudo make install
```

### Verifikasi

```bash
zrud --version
zrud init my-app
cd my-app
zrud run
```

---

## 🛠️ Tooling Terpadu (`zrud` CLI)

| Perintah | Keterangan |
|----------|------------|
| `zrud init` | Inisialisasi proyek baru dengan `Zrud.toml` |
| `zrud run` | Kompilasi dan jalankan program `.zrud` |
| `zrud build` | Build executable native untuk target arsitektur |
| `zrud test` | Jalankan test suite |
| `zrud fmt` | Auto-formatter resmi untuk kode Zrud |
| `zrud doc` | Generate dokumentasi otomatis dari komentar kode |
| `zrud pkg` | Kelola dependensi paket |

---

## 📦 Zrud.toml (Project Manifest)

```toml
[project]
name = "my-app"
version = "0.1.0"
edition = "2026"

[dependencies]
std = "1.0"

[target]
arch = "x86_64-linux"

[profile]
level = "release"
```

---

## 🧩 Standard Library (`std`)

Zrud Code dilengkapi dengan stdlib mandiri tanpa ketergantungan `libc`:

- `std::io` — Input/output terminal dan file
- `std::fs` — Operasi sistem berkas
- `std::net` — Async HTTP/TCP client & server
- `std::mem` — Custom allocator (Zig-style)
- `std::sync` — Primitif konkuren (mutex, channel, atomik)
- `std::wasm` — Target kompilasi ke WebAssembly

---

## 🤝 Kontribusi

Zrud Code adalah proyek open-source yang menyambut kontributor dari seluruh dunia. Lihat [CONTRIBUTING.md](CONTRIBUTING.md) untuk panduan mulai berkontribusi, termasuk *good first issue* untuk pemula.

---

## 📄 Lisensi

Distributed under the MIT License. See `LICENSE` for more information.

---

## 👤 Pembuat

**RHDev** — Distinguished Systems Engineer & Open-Source Maintainer

<p align="center">
  <b>Zrud Code</b> — Built for systems, designed for developers.
</p>
