# Elden Ring Weapon Scaling Calculator

Aplikasi **console (C++)** untuk menghitung damage senjata berdasarkan stat karakter dan *scaling grade* tiap senjata, terinspirasi dari mekanik **Elden Ring** (contoh: satu senjata bisa memiliki scaling `Arc C` dan `Dex D`).

Proyek ini dibuat untuk **Tugas Besar Struktur Data**. Seluruh struktur data dibuat sendiri dengan `struct` dan pointer, **tanpa library ADT siap pakai** (tanpa `std::list`, `vector`, `stack`, dan sejenisnya).

> **Catatan:** rumus, koefisien grade, dan data senjata adalah **aproksimasi untuk keperluan tugas**, bukan data resmi game. Hasil perhitungan tidak dijamin sama dengan Elden Ring asli.

---

### Anggota Kelompok :
- Sri Indrawati As Zahra (103052500013)
- Michael Evrad Grimne. K (103052500028)
- Arfan Hashif Hairuman (103052500101)

## Daftar Isi

- [Fitur](#fitur)
- [Struktur Data dan Tipe Data](#struktur-data-dan-tipe-data)
- [Struktur Proyek](#struktur-proyek)
- [Cara Compile dan Menjalankan](#cara-compile-dan-menjalankan)
- [Daftar Menu](#daftar-menu)
- [Contoh Output](#contoh-output)
- [Rumus Perhitungan](#rumus-perhitungan)
- [Ringkasan Fungsi per File](#ringkasan-fungsi-per-file)
- [Disclaimer](#disclaimer)

---

## Fitur

- Menambah, melihat, dan menghapus senjata
- Menambah, mengubah, dan menghapus scaling (stat dan grade) pada senjata
- Mengubah stat karakter (Str, Dex, Int, Fai, Arc)
- Menghitung damage satu senjata beserta rincian bonus tiap stat
- Membandingkan damage semua senjata sekaligus
- Input tidak peka huruf besar/kecil (`moonveil` sama dengan `Moonveil`)
- Validasi input (angka, nama stat, grade)

---

## Struktur Data dan Tipe Data

### Struktur data

| Struktur | Jenis | Dipakai untuk | File |
|---|---|---|---|
| **Singly Linked List** | Linier | Daftar senjata (`Weapon`) dan daftar scaling (`Scaling`) | `weapon.h` |
| **Multi Linked List** | Nonlinier | Setiap senjata menunjuk ke daftar scaling miliknya lewat `scalingHead` | `weapon.h` |

```
LIST INDUK (daftar senjata)             LIST ANAK (scaling tiap senjata)

head --> [Uchigatana] --scalingHead-->  [Str D] --> [Dex C] --> nullptr
              |
              | next
              v
         [Moonveil]   --scalingHead-->  [Str E] --> [Int B] --> nullptr
              |
              | next
              v
         [Rivers of Blood] -scalingHead-> [Dex D] --> [Arc C] --> nullptr
              |
              v
          nullptr
```

Jumlah scaling tiap senjata berbeda-beda, sehingga list anak lebih cocok daripada array berukuran tetap. Menghapus senjata akan menghapus **semua scaling-nya terlebih dahulu** agar tidak terjadi *memory leak*.

### Tipe data

| Kelompok | Tipe | Pemakaian |
|---|---|---|
| **Primitif** | `int` | Base damage, nilai stat, koefisien, hasil damage, status fungsi (1 berhasil, 0 gagal) |
| **Primitif** | `char` | Grade scaling (`S`, `A`, `B`, `C`, `D`, `E`) |
| **Non-primitif** | `struct` | `Weapon`, `Scaling`, `WeaponList`, `CharStats`, `AppState` |
| **Non-primitif** | `string` | Nama senjata dan nama stat |

Perhitungan memakai **bilangan bulat** (persen dan permil), sehingga tidak memakai `double` maupun `bool`.

---

## Struktur Proyek

```
.
├── main.cpp     # Titik masuk program: loop menu dan switch
├── menu.h       # Antarmuka console dan penghubung semua fitur
├── weapon.h     # Singly Linked List + Multi Linked List (inti struktur data)
├── damage.h     # Mekanik scaling damage dan stat karakter
├── util.h       # Fungsi bantu: input aman dan pencocokan teks
└── README.md
```

Semua file `.h` berisi implementasi (*header-only*, memakai `inline`), sehingga cukup meng-compile `main.cpp`.

---

## Cara Compile dan Menjalankan

Membutuhkan compiler C++ (g++, clang, atau MinGW).

```bash
g++ -Wall -Wextra -o elden main.cpp
./elden            # Linux / macOS
elden.exe          # Windows
```

Pengguna Dev-C++ atau Code::Blocks: buka `main.cpp` dan pastikan semua file `.h` berada di folder yang sama.

---

## Daftar Menu

| Menu | Fungsi |
|---|---|
| 1 | Tambah senjata |
| 2 | Tambah / ubah scaling senjata |
| 3 | Hapus scaling senjata |
| 4 | Hapus senjata (beserta semua scaling-nya) |
| 5 | Lihat semua senjata |
| 6 | Ubah stat karakter (nilai 1-99) |
| 7 | Lihat stat karakter |
| 8 | Hitung damage satu senjata |
| 9 | Hitung damage semua senjata |
| 0 | Keluar |

Saat pertama dijalankan, program sudah berisi data contoh: Uchigatana, Moonveil, Rivers of Blood, dan Claymore. Semua stat karakter awal bernilai 10.

---

## Contoh Output

Menu 5 (lihat semua senjata):

```
1. Uchigatana | Base: 115
   Scaling: Str D, Dex C
2. Moonveil | Base: 120
   Scaling: Str E, Int B
3. Rivers of Blood | Base: 105
   Scaling: Dex D, Arc C
4. Claymore | Base: 130
   Scaling: Str D, Dex D
```

Menu 6 (ubah Arc menjadi 40), lalu menu 8 (Rivers of Blood):

```
Stat: Str 10 | Dex 10 | Int 10 | Fai 10 | Arc 40
Rivers of Blood (Base 105)
  Dex 10 (D) -> +9
  Arc 40 (C) -> +40
  TOTAL: 154
```

Menu 9 (damage semua senjata dengan stat yang sama):

```
Stat: Str 10 | Dex 10 | Int 10 | Fai 10 | Arc 40
  Uchigatana: 140
  Moonveil: 148
  Rivers of Blood: 154
  Claymore: 152
```

---

## Rumus Perhitungan

```
bonus = baseDamage x gradeCoef x statCurve / 100000
total = baseDamage + jumlah semua bonus
```

Angka `100000` berasal dari 100 (koefisien dalam persen) dikali 1000 (kurva dalam permil). Hasil pembagian bilangan bulat dibulatkan ke bawah.

**Koefisien grade (persen):**

| Grade | S | A | B | C | D | E |
|---|---|---|---|---|---|---|
| Koefisien | 140 | 110 | 80 | 55 | 35 | 15 |

**Kurva stat (permil, dengan *soft cap*):**

| Nilai stat | Rumus | Rentang hasil |
|---|---|---|
| 1 - 20 | `25 x stat` | 0 - 500 (naik cepat) |
| 21 - 60 | `500 + 10 x (stat - 20)` | 500 - 900 (melambat) |
| 61 - 99 | `900 + 100 x (stat - 60) / 39` | 900 - 1000 (hampir datar) |

**Contoh:** Rivers of Blood (base 105), Arc C, Arc 40:
`105 x 55 x 700 / 100000 = 40` (kurva stat 40 = `500 + 10 x 20 = 700`).

---

## Ringkasan Fungsi per File

### `util.h`

| Fungsi | Tujuan |
|---|---|
| `toLowerStr` | Mengubah teks menjadi huruf kecil |
| `sameText` | Membandingkan dua teks tanpa peduli huruf besar/kecil |
| `readLine` | Menampilkan prompt dan membaca satu baris input |
| `readInt` | Membaca bilangan bulat dengan aman (`-1` jika tidak valid) |
| `normalizeStat` | Merapikan nama stat (`"dex"` menjadi `"Dex"`) |
| `normalizeGrade` | Merapikan grade (`"b"` menjadi `'B'`) |

### `weapon.h`

| Fungsi | Tujuan |
|---|---|
| `initList` | Mengosongkan list senjata |
| `findWeapon` | Mencari senjata berdasarkan nama |
| `insertWeapon` | Menambah senjata di akhir list (menolak nama ganda) |
| `addScaling` | Menambah scaling ke senjata, atau memperbarui grade jika stat sudah ada |
| `deleteScaling` | Menghapus satu scaling dari senjata |
| `deleteWeapon` | Menghapus senjata beserta semua scaling-nya |
| `displayAll` | Menampilkan semua senjata dan scaling-nya |
| `clearAll` | Membebaskan seluruh memori list |

### `damage.h`

| Fungsi | Tujuan |
|---|---|
| `resetStats` | Mengisi semua stat dengan satu nilai |
| `getStatValue` / `setStatValue` | Membaca / mengubah stat berdasarkan nama |
| `showStats` | Menampilkan stat karakter |
| `gradeCoef` | Mengubah grade menjadi koefisien (persen) |
| `statCurve` | Mengubah nilai stat menjadi faktor 0-1000 (soft cap) |
| `calcBonus` | Menghitung bonus damage dari satu scaling |
| `calcDamage` | Menghitung total damage (menelusuri list scaling) |
| `showDamage` | Menampilkan rincian bonus per stat dan total |

### `menu.h`

| Fungsi | Tujuan |
|---|---|
| `initApp` / `closeApp` | Menyiapkan data awal / membebaskan memori |
| `seedData` | Mengisi data contoh |
| `printMenu` | Mencetak daftar menu |
| `handleAddWeapon` | Menu 1 |
| `handleAddScaling` | Menu 2 |
| `handleDeleteScaling` | Menu 3 |
| `handleDeleteWeapon` | Menu 4 |
| `handleSetStat` | Menu 6 |
| `handleCalc` | Menu 8 |
| `handleCalcAll` | Menu 9 |

### `main.cpp`

`main` menjalankan loop menu: menampilkan menu, membaca pilihan, memanggil handler lewat `switch`, dan membersihkan memori saat keluar.

---

## Disclaimer

Proyek ini adalah karya penggemar untuk keperluan pembelajaran dan **tidak berafiliasi dengan FromSoftware atau Bandai Namco**. *Elden Ring* dan nama senjata yang disebut adalah milik pemegang hak masing-masing. Data dan rumus yang dipakai hanya pendekatan untuk tujuan demonstrasi struktur data.
