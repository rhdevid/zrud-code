# Spesifikasi Bahasa Zrud Code

Zrud Code adalah bahasa pemrograman kompilasi yang dirancang untuk kecepatan dan ringan-nya melebihi Rust, dengan sintaks campuran JavaScript + Rust, dan gaya tulisan eksplisit seperti TypeScript.

## Ekstensi File

- `.zrud` — file sumber utama
- `.zd` — alias untuk file sumber

## Sintaks Dasar

### Deklarasi Variabel

```zrud
const nama: string = "Zrud";      // tidak bisa diubah
let umur: i32 = 5;                // bisa diubah
let aktif: bool = true;
let nilai: f64 = 3.14;
```

### Fungsi

```zrud
fn tambah(a: i32, b: i32) -> i32 {
    return a + b;
}

fn sapaan(nama: string) -> void {
    print("Halo, " + nama);
}
```

### Tipe Data

| Tipe | Keterangan |
|------|------------|
| `i8`, `i16`, `i32`, `i64` | Integer bertanda |
| `u8`, `u16`, `u32`, `u64` | Integer tanpa tanda |
| `f32`, `f64` | Floating point |
| `bool` | true / false |
| `string` | Teks UTF-8 |
| `void` | Tidak ada nilai kembali |

### Struktur Kontrol

```zrud
if kondisi {
    // blok
} else if kondisi2 {
    // blok
} else {
    // blok
}

while kondisi {
    // blok
}

for i in 0..10 {
    // blok
}

match nilai {
    1 => { print("satu"); }
    2 => { print("dua"); }
    _ => { print("lainnya"); }
}
```

### Interface dan Impl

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
async fn ambilData() -> string {
    // ...
}

let data: string = await ambilData();
```

## Kompilasi

```bash
zrudc program.zrud -o program
./program
```

Dibuat oleh RHDev
