# Aplikasi Pengelolaan Data Kejuaraan dan Perlombaan

Tugas Besar Mata Kuliah Struktur Data (S1 Teknologi Informasi, Telkom University Surabaya) yang mengimplementasikan struktur data **Multi Linked List (Model 3)** dengan relasi *Many-to-Many (N to M)* menggunakan bahasa C++ dan konsep Abstract Data Type (ADT).

## Arsitektur Struktur Data

* **List Parent (Peserta):** Singly Linked List (`Insert First`)
* **List Child (Kejuaraan):** Doubly Linked List (`Insert Last`)
* **List Relasi (Keikutsertaan):** Singly Linked List (`Insert After`)

## Fitur Utama

1. Tambah data peserta
2. Tambah data kejuaraan
3. Daftarkan peserta ke kejuaraan
4. Hapus data peserta (beserta relasi terkait)
5. Hapus data kejuaraan (beserta relasi terkait)
6. Tampilkan seluruh peserta beserta kejuaraan yang diikuti
7. Tampilkan daftar peserta berdasarkan kejuaraan tertentu
8. Tampilkan daftar kejuaraan berdasarkan peserta tertentu
9. Tampilkan kejuaraan terfavorit dan peserta dengan keikutsertaan paling sedikit

## Struktur Berkas

* `kejuaraan.h` — Deklarasi struct, pointer, dan primitif ADT
* `Kejuaraan.cpp` — Implementasi fungsi dan prosedur ADT
* `main.cpp` — Program utama, data awal, dan antarmuka menu konsol

## Cara Menjalankan

Kompilasi seluruh berkas `.cpp` menggunakan compiler C++ (`g++`):

```bash
g++ main.cpp Kejuaraan.cpp -o program
./program
