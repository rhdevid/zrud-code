# Zrud Code

Bahasa pemrograman kompilasi cepat dan ringan, lebih cepat dari Rust, dengan sintaks campuran JavaScript + Rust, dan gaya tulisan yang eksplisit seperti TypeScript.

## Fitur

- **Ekstensi file**: `.zrud` (sumber), `.zd` (alias)
- **Sintaks**: JavaScript + Rust (let/const, fn, ->, match, impl, interface, async/await)
- **Typing**: Eksplisit dan ketat seperti TypeScript
- **Target**: Kode mesin native via C++ compiler
- **Digunakan untuk**: Web, game, aplikasi desktop, sistem

## Contoh

```zrud
fn main() -> void {
    const nama: string = "Zrud";
    print("Halo, " + nama);
}
```

## Build

```bash
mkdir build && cd build
cmake ..
make
./zrudc program.zrud -o program
```

## Lisensi

MIT

Dibuat oleh RHDev
