# Aplikasi Pengelolaan Data Kejuaraan dan Perlombaan

![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=flat-square&logo=c%2B%2B)
![Data Structure](https://img.shields.io/badge/Data%20Structure-Multi%20Linked%20List%20Model%203-2EA44F?style=flat-square)
![Institution](https://img.shields.io/badge/Telkom%20University-Surabaya-E31E24?style=flat-square)

## Deskripsi Proyek

Aplikasi berbasis konsol (_Command-Line Interface_) berbahasa C++ untuk mengelola data peserta, daftar kejuaraan, serta relasi keikutsertaan dengan hubungan _Many-to-Many_ (`N to M`). Proyek ini dikembangkan untuk memenuhi Tugas Besar Mata Kuliah **Struktur Data** (Program Studi S1 Teknologi Informasi, Telkom University Surabaya) dengan menerapkan konsep _Abstract Data Type_ (ADT) dan alokasi memori dinamis berbasis pointer tanpa menggunakan container pustaka standar (`vector` atau `list`).

---

## Fitur Program

1. **Tambah Data Peserta** — Menyisipkan data peserta baru di awal _list_ (`Insert First`) dengan validasi keunikan ID dan input numerik usia.
2. **Tambah Data Kejuaraan** — Menyisipkan data kejuaraan baru di akhir _list_ (`Insert Last`) dengan validasi keunikan ID dan input numerik tahun.
3. **Daftarkan Peserta ke Kejuaraan** — Membentuk relasi keikutsertaan (`Insert After`) dengan validasi keberadaan ID peserta maupun kejuaraan serta pencegahan relasi ganda.
4. **Hapus Data Peserta** — Menghapus data peserta tertentu beserta seluruh relasi keikutsertaannya secara berantai (_cascade delete_).
5. **Hapus Data Kejuaraan** — Menghapus data kejuaraan pada posisi awal, tengah, maupun akhir _list_ beserta seluruh relasi terkait.
6. **Tampilkan Seluruh Peserta & Kejuaraannya** — Menampilkan seluruh data peserta beserta daftar kejuaraan yang diikuti.
7. **Tampilkan Peserta Berdasarkan Kejuaraan** — Menampilkan daftar peserta yang terdaftar pada suatu kejuaraan tertentu.
8. **Tampilkan Kejuaraan Berdasarkan Peserta** — Menampilkan daftar kejuaraan yang diikuti oleh seorang peserta tertentu.
9. **Statistik Kejuaraan & Peserta** — Menampilkan kejuaraan paling diminati (peserta terbanyak) dan peserta dengan keikutsertaan paling sedikit, termasuk penanganan kondisi nilai seri.

---

## Struktur Data

Program mengimplementasikan **Multi Linked List Model 3**, di mana entitas utama dan relasinya dipisahkan ke dalam tiga _list_ terpisah untuk menghindari duplikasi data serta mendukung penelusuran dua arah:

| List                            | Jenis Linked List  | Metode Insert  | Pointer Akses             | Keterangan                                                                               |
| :------------------------------ | :----------------- | :------------- | :------------------------ | :--------------------------------------------------------------------------------------- |
| **List Parent** (Peserta)       | Singly Linked List | `Insert First` | `firstParent`             | Menyimpan node informasi peserta (`idPeserta`, `namaPeserta`, `asalInstansi`, `usia`)    |
| **List Child** (Kejuaraan)      | Doubly Linked List | `Insert Last`  | `firstChild`, `lastChild` | Menyimpan node informasi kejuaraan (`idKejuaraan`, `namaKejuaraan`, `kategori`, `tahun`) |
| **List Relasi** (Keikutsertaan) | Singly Linked List | `Insert After` | `firstRelasi`             | Menyimpan pointer `peserta` dan `kejuaraan` untuk menghubungkan relasi `N to M`          |

### Skema Keterhubungan Pointer

```text
[ListParent] ──> [ Peserta ] ──> [ Peserta ] ──> NIL
                      ▲               ▲
                      │               │
[ListRelasi] ──> [ Relasi  ] ──> [ Relasi  ] ──> NIL
                      │               │
                      ▼               ▼
[ListChild ] ──> [Kejuaraan] <=> [Kejuaraan] ──> NIL
```

### Struktur Berkas

```text
champions-tools/
├── Kejuaraan.h      # Deklarasi struct, pointer ADT, dan prototipe primitif/prosedur/fungsi
├── Kejuaraan.cpp    # Implementasi operasi primitif, fitur utama, dan subprogram bantu
├── main.cpp         # Inisialisasi list, data awal, dan antarmuka menu konsol
└── README.md        # Dokumentasi proyek
```

---

## Cara Menjalankan Program

### Prasyarat

- Kompiler C++ (`g++` / MinGW / TDM-GCC) yang mendukung standar C++11 atau lebih baru.

### Langkah Kompilasi & Eksekusi

1. **Kloning repository ini:**

   ```bash
   git clone [https://github.com/easyfoxy/champions-tools.git](https://github.com/easyfoxy/champions-tools.git)
   cd champions-tools
   ```

2. **Kompilasi seluruh berkas `.cpp`:**

   ```bash
   g++ main.cpp Kejuaraan.cpp -o program
   ```

3. **Jalankan program hasil kompilasi:**
   - **Linux / macOS:**
     ```bash
     ./program
     ```
   - **Windows (PowerShell / CMD):**
     ```powershell
     .\program.exe
     ```

---

## Daftar Anggota Kelompok

| Nama Lengkap               | NIM            | Kelas / Program Studi             |
| :------------------------- | :------------- | :-------------------------------- |
| **Amalia Khansa Kamini**   | `108092500015` | IT-08-01 / S1 Teknologi Informasi |
| **Esya Firman Febriansah** | `108092500027` | IT-08-01 / S1 Teknologi Informasi |
