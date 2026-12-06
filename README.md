# Aplikasi Pengelolaan Data Kejuaraan dan Perlombaan

![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=flat-square&logo=c%2B%2B)
![Data Structure](https://img.shields.io/badge/Data%20Structure-Multi%20Linked%20List%20Model%203-2EA44F?style=flat-square)
![Institution](https://img.shields.io/badge/Telkom%20University-Surabaya-E31E24?style=flat-square)

Aplikasi berbasis konsol (_Command-Line Interface_) untuk mengelola data peserta, daftar kejuaraan, serta relasi keikutsertaan yang bersifat _Many-to-Many_ ($N \text{ to } M$). Proyek ini disusun untuk memenuhi Tugas Besar Mata Kuliah **Struktur Data** (Program Studi S1 Teknologi Informasi, Telkom University Surabaya) dengan menerapkan konsep _Abstract Data Type_ (ADT) dan alokasi memori dinamis murni menggunakan pointer.

---

## Daftar Isi

- [Arsitektur Struktur Data](#arsitektur-struktur-data)
- [Fitur Utama](#fitur-utama)
- [Struktur Berkas](#struktur-berkas)
- [Prasyarat & Instalasi](#prasyarat--instalasi)
- [Panduan Penggunaan](#panduan-penggunaan)
- [Tim Penyusun](#tim-penyusun)

---

## Arsitektur Struktur Data

Aplikasi ini mengimplementasikan **Multi Linked List Model 3**, di mana entitas utama dan relasinya dipisahkan ke dalam tiga _list_ berbeda guna menghindari duplikasi data serta mempermudah penelusuran dua arah:

| Komponen List              | Jenis Struktur Data | Metode Penyisipan | Pointer Akses             | Peran & Kompleksitas Insert                      |
| :------------------------- | :------------------ | :---------------- | :------------------------ | :----------------------------------------------- |
| **Parent** (Peserta)       | Singly Linked List  | `Insert First`    | `firstParent`             | Menyimpan data induk peserta — $O(1)$            |
| **Child** (Kejuaraan)      | Doubly Linked List  | `Insert Last`     | `firstChild`, `lastChild` | Menyimpan data kejuaraan — $O(1)$                |
| **Relasi** (Keikutsertaan) | Singly Linked List  | `Insert After`    | `firstRelasi`             | Menghubungkan node _Parent_ dan _Child_ — $O(1)$ |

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

---

## Fitur Utama

Seluruh 9 fungsionalitas utama telah diimplementasikan beserta validasi masukan dan perlindungan integritas memori:

1. **Tambah Data Peserta** — Menyisipkan data peserta baru di awal _list_ (`Insert First`) dengan validasi ID unik dan input numerik usia.
2. **Tambah Data Kejuaraan** — Menyisipkan data kejuaraan baru di akhir _list_ (`Insert Last`) dengan validasi ID unik dan input numerik tahun.
3. **Daftarkan Peserta ke Kejuaraan** — Membuat node relasi baru (`Insert After`) setelah memverifikasi keberadaan kedua ID dan menolak pendaftaran ganda.
4. **Hapus Data Peserta** — Menghapus data peserta tertentu beserta seluruh relasi keikutsertaannya secara berantai (_cascade delete_) untuk mencegah _dangling pointer_.
5. **Hapus Data Kejuaraan** — Menghapus data kejuaraan pada posisi awal, tengah, maupun akhir _Doubly Linked List_ beserta seluruh relasi terkait.
6. **Tampilkan Seluruh Peserta & Kejuaraannya** — Menampilkan daftar lengkap peserta beserta seluruh kompetisi yang diikuti.
7. **Tampilkan Peserta Berdasarkan Kejuaraan** — Menampilkan daftar peserta yang terdaftar pada suatu kejuaraan tertentu.
8. **Tampilkan Kejuaraan Berdasarkan Peserta** — Menampilkan daftar kejuaraan yang diikuti oleh seorang peserta tertentu.
9. **Statistik Kejuaraan & Peserta** — Menampilkan kejuaraan paling diminati (jumlah peserta terbanyak) serta peserta dengan keikutsertaan paling sedikit, termasuk penanganan kondisi nilai seri (_tie_).

---

## Struktur Berkas

```text
champions-tools/
├── Kejuaraan.h      # Deklarasi struct, pointer ADT, dan prototipe fungsi/prosedur
├── Kejuaraan.cpp    # Implementasi operasi primitif, fitur utama, dan helper static
├── main.cpp         # Inisialisasi list, data awal (dummy), dan antarmuka menu CLI
└── README.md        # Dokumentasi proyek
```

---

## Prasyarat & Instalasi

### Prasyarat

- Kompiler C++ yang mendukung standar C++11 atau lebih baru (seperti `g++` / MinGW / TDM-GCC).

### Langkah Kompilasi & Eksekusi

1. **Kloning repository ini:**

   ```bash
   git clone [https://github.com/easyfoxy/champions-tools.git](https://github.com/easyfoxy/champions-tools.git)
   cd champions-tools
   ```

2. **Kompilasi seluruh berkas sumber:**

   ```bash
   g++ main.cpp Kejuaraan.cpp -o program
   ```

3. **Jalankan aplikasi:**
   - **Linux / macOS:**
     ```bash
     ./program
     ```
   - **Windows (Command Prompt / PowerShell):**
     ```powershell
     .\program.exe
     ```

---

## Panduan Penggunaan

Saat program dijalankan, sistem otomatis memuat data awal (**2 peserta**, **2 kejuaraan**, dan **3 relasi**) sehingga seluruh fitur tampilan maupun statistik dapat langsung diuji tanpa perlu mengisi data dari awal.

```text
============================================================
     APLIKASI PENGELOLAAN DATA KEJUARAAN DAN PERLOMBAAN
============================================================
1. Tambah Data Peserta
2. Tambah Data Kejuaraan
3. Daftarkan Peserta ke Kejuaraan
4. Hapus Data Peserta
5. Hapus Data Kejuaraan
6. Tampilkan Seluruh Peserta dan Kejuaraannya
7. Tampilkan Peserta Berdasarkan Kejuaraan
8. Tampilkan Kejuaraan Berdasarkan Peserta
9. Tampilkan Kejuaraan Terfavorit & Peserta Tersedikit
0. Keluar
============================================================
Pilih menu :
```

---

## Tim Penyusun

| Nama Lengkap               | NIM            | Program Studi          |
| :------------------------- | :------------- | :--------------------- |
| **Amalia Khansa Kamini**   | `108092500015` | S1 Teknologi Informasi |
| **Esya Firman Febriansah** | `108092500027` | S1 Teknologi Informasi |
