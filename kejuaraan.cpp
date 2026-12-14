#include "kejuaraan.h"
#include <iomanip>
#include <cstdlib>

const int LM = 60;

void bersihkanLayar() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

string inputStr(string label) {
    string s;
    cout << label;
    getline(cin >> ws, s);
    return s;
}

int inputInt(string label) {
    int x;
    cout << label;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input harus angka! " << label;
    }
    cin.ignore(1000, '\n');
    return x;
}

int hitungRelasi(ListRelasi LR, adrParent P, adrChild C) {
    int n = 0;
    adrRelasi R = LR.firstRelasi;
    while (R != Nil) {
        if ((P != Nil && R->peserta == P) || (C != Nil && R->kejuaraan == C)) {
            n++;
        }
        R = R->next;
    }
    return n;
}

string fit(string s, int w) {
    if ((int)s.size() > w) {
        s = s.substr(0, w - 3) + "...";
    }
    return s + string(w - s.size(), ' ');
}

void garisKartu() {
    cout << string(LM, '-') << endl;
}

void infoBaris(string label, string nilai) {
    cout << "    " << left << setw(10) << label << ": " << nilai << endl;
}

void kartuPeserta(int no, adrParent P) {
    cout << " " << no << ". " << P->info.namaPeserta << endl;
    infoBaris("ID", P->info.idPeserta);
    infoBaris("Instansi", P->info.asalInstansi);
    infoBaris("Usia", to_string(P->info.usia) + " tahun");
}

void kartuKejuaraan(int no, adrChild C) {
    cout << " " << no << ". " << C->info.namaKejuaraan << endl;
    infoBaris("ID", C->info.idKejuaraan);
    infoBaris("Kategori", C->info.kategori);
    infoBaris("Tahun", to_string(C->info.tahun));
}

void subBaris(string label, string nilai) {
    cout << "           " << left << setw(9) << label << ": " << nilai << endl;
}

void daftarKejuaraan(ListRelasi LR, adrParent P) {
    int n = hitungRelasi(LR, P, Nil);
    int no = 0;
    infoBaris("Kejuaraan", to_string(n) + " diikuti");
    if (n == 0) {
        cout << "      (belum mengikuti kejuaraan apa pun)" << endl;
    }
    adrRelasi R = LR.firstRelasi;
    while (R != Nil) {
        if (R->peserta == P) {
            cout << "      " << ++no << ") " << R->kejuaraan->info.namaKejuaraan << endl;
            subBaris("ID", R->kejuaraan->info.idKejuaraan);
            subBaris("Kategori", R->kejuaraan->info.kategori);
            subBaris("Tahun", to_string(R->kejuaraan->info.tahun));
        }
        R = R->next;
    }
}

void daftarPeserta(ListRelasi LR, adrChild C) {
    int n = hitungRelasi(LR, Nil, C);
    int no = 0;
    infoBaris("Peserta", to_string(n) + " terdaftar");
    if (n == 0) {
        cout << "      (belum ada peserta yang mengikuti kejuaraan ini)" << endl;
    }
    adrRelasi R = LR.firstRelasi;
    while (R != Nil) {
        if (R->kejuaraan == C) {
            cout << "      " << ++no << ") " << R->peserta->info.namaPeserta << endl;
            subBaris("ID", R->peserta->info.idPeserta);
            subBaris("Instansi", R->peserta->info.asalInstansi);
            subBaris("Usia", to_string(R->peserta->info.usia) + " tahun");
        }
        R = R->next;
    }
}

void cetakJudul(string teks, int lebar) {
    int sisa = lebar - (int)teks.size();
    cout << string(lebar, '=') << endl
         << string(sisa / 2, ' ') << teks << endl
         << string(lebar, '=') << endl;
}

void jeda() {
    cout << "\nTekan Enter untuk kembali ke menu...";
    cin.get();
}

void tampilMenu() {
    bersihkanLayar();
    string m[18] = {
        "=",
        "   APLIKASI PENGELOLAAN DATA KEJUARAAN DAN PERLOMBAAN",
        "=",
        "KELOLA DATA",
        "  [1] Tambah Data Peserta",
        "  [2] Tambah Data Kejuaraan",
        "  [3] Daftarkan Peserta ke Kejuaraan",
        "  [4] Hapus Data Peserta",
        "  [5] Hapus Data Kejuaraan",
        "-",
        "TAMPILKAN DATA",
        "  [6] Seluruh Peserta dan Kejuaraannya",
        "  [7] Peserta Berdasarkan Kejuaraan",
        "  [8] Kejuaraan Berdasarkan Peserta",
        "  [9] Kejuaraan Terfavorit & Peserta Tersedikit",
        "-",
        "  [0] Keluar",
        "="
    };
    for (int i = 0; i < 18; i++) {
        string x = m[i];
        if (x == "=" || x == "-") {
            cout << "+" << string(LM - 2, x[0]) << "+" << endl;
        } else {
            cout << "| " << fit(x, LM - 4) << " |" << endl;
        }
    }
    cout << "  Pilih menu : ";
}

void createListParent(ListParent &LP) {
    LP.firstParent = Nil;
}

void createListChild(ListChild &LC) {
    LC.firstChild = Nil;
    LC.lastChild = Nil;
}

void createListRelasi(ListRelasi &LR) {
    LR.firstRelasi = Nil;
}

adrParent alokasiParent(Peserta x) {
    adrParent P = new ElmParent;
    P->info = x;
    P->next = Nil;
    return P;
}

adrChild alokasiChild(Kejuaraan x) {
    adrChild C = new ElmChild;
    C->info = x;
    C->next = Nil;
    C->prev = Nil;
    return C;
}

adrRelasi alokasiRelasi(adrParent P, adrChild C) {
    adrRelasi R = new ElmRelasi;
    R->peserta = P;
    R->kejuaraan = C;
    R->next = Nil;
    return R;
}

void dealokasiParent(adrParent &P) {
    delete P;
    P = Nil;
}

void dealokasiChild(adrChild &C) {
    delete C;
    C = Nil;
}

void dealokasiRelasi(adrRelasi &R) {
    delete R;
    R = Nil;
}

void insertFirstParent(ListParent &LP, adrParent P) {
    P->next = LP.firstParent;
    LP.firstParent = P;
}

void insertLastChild(ListChild &LC, adrChild C) {
    if (LC.firstChild == Nil) {
        LC.firstChild = C;
        LC.lastChild = C;
    } else {
        C->prev = LC.lastChild;
        LC.lastChild->next = C;
        LC.lastChild = C;
    }
}

void insertAfterRelasi(ListRelasi &LR, adrRelasi Prec, adrRelasi R) {
    if (LR.firstRelasi == Nil) {
        LR.firstRelasi = R;
    } else if (Prec != Nil) {
        R->next = Prec->next;
        Prec->next = R;
    }
}

adrParent searchParent(ListParent LP, string idPeserta) {
    adrParent P = LP.firstParent;
    while (P != Nil) {
        if (P->info.idPeserta == idPeserta) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

adrChild searchChild(ListChild LC, string idKejuaraan) {
    adrChild C = LC.firstChild;
    while (C != Nil) {
        if (C->info.idKejuaraan == idKejuaraan) {
            return C;
        }
        C = C->next;
    }
    return Nil;
}

adrRelasi searchRelasi(ListRelasi LR, adrParent P, adrChild C) {
    adrRelasi R = LR.firstRelasi;
    while (R != Nil) {
        if (R->peserta == P && R->kejuaraan == C) {
            return R;
        }
        R = R->next;
    }
    return Nil;
}

void deleteRelasiByEntity(ListRelasi &LR, adrParent P, adrChild C) {
    adrRelasi R = LR.firstRelasi;
    adrRelasi Prec = Nil;
    while (R != Nil) {
        adrRelasi Next = R->next;
        if ((P != Nil && R->peserta == P) || (C != Nil && R->kejuaraan == C)) {
            if (Prec == Nil) {
                LR.firstRelasi = Next;
            } else {
                Prec->next = Next;
            }
            dealokasiRelasi(R);
        } else {
            Prec = R;
        }
        R = Next;
    }
}

void deleteParent(ListParent &LP, ListRelasi &LR, string idPeserta) {
    if (LP.firstParent == Nil) {
        cout << "List peserta masih kosong." << endl;
        return;
    }
    adrParent P = LP.firstParent;
    adrParent Prec = Nil;
    while (P != Nil && P->info.idPeserta != idPeserta) {
        Prec = P;
        P = P->next;
    }
    if (P == Nil) {
        cout << "Data peserta dengan ID " << idPeserta << " tidak ditemukan." << endl;
        return;
    }
    deleteRelasiByEntity(LR, P, Nil);
    if (Prec == Nil) {
        LP.firstParent = P->next;
    } else {
        Prec->next = P->next;
    }
    dealokasiParent(P);
    cout << "Data peserta beserta relasinya berhasil dihapus." << endl;
}

void deleteChild(ListChild &LC, ListRelasi &LR, string idKejuaraan) {
    if (LC.firstChild == Nil) {
        cout << "List kejuaraan masih kosong." << endl;
        return;
    }
    adrChild C = searchChild(LC, idKejuaraan);
    if (C == Nil) {
        cout << "Data kejuaraan dengan ID " << idKejuaraan << " tidak ditemukan." << endl;
        return;
    }
    deleteRelasiByEntity(LR, Nil, C);
    if (C == LC.firstChild && C == LC.lastChild) {
        LC.firstChild = Nil;
        LC.lastChild = Nil;
    } else if (C == LC.firstChild) {
        LC.firstChild = C->next;
        LC.firstChild->prev = Nil;
    } else if (C == LC.lastChild) {
        LC.lastChild = C->prev;
        LC.lastChild->next = Nil;
    } else {
        C->prev->next = C->next;
        C->next->prev = C->prev;
    }
    dealokasiChild(C);
    cout << "Data kejuaraan beserta relasinya berhasil dihapus." << endl;
}

void tambahPeserta(ListParent &LP) {
    string id = inputStr("Masukkan ID Peserta    : ");
    if (searchParent(LP, id) != Nil) {
        cout << "Gagal: ID Peserta sudah terdaftar." << endl;
        return;
    }
    Peserta x;
    x.idPeserta = id;
    x.namaPeserta = inputStr("Masukkan Nama Peserta  : ");
    x.asalInstansi = inputStr("Masukkan Asal Instansi : ");
    x.usia = inputInt("Masukkan Usia          : ");
    insertFirstParent(LP, alokasiParent(x));
    cout << "Data peserta berhasil ditambahkan." << endl;
}

void tambahKejuaraan(ListChild &LC) {
    string id = inputStr("Masukkan ID Kejuaraan   : ");
    if (searchChild(LC, id) != Nil) {
        cout << "Gagal: ID Kejuaraan sudah terdaftar." << endl;
        return;
    }
    Kejuaraan x;
    x.idKejuaraan = id;
    x.namaKejuaraan = inputStr("Masukkan Nama Kejuaraan : ");
    x.kategori = inputStr("Masukkan Kategori       : ");
    x.tahun = inputInt("Masukkan Tahun          : ");
    insertLastChild(LC, alokasiChild(x));
    cout << "Data kejuaraan berhasil ditambahkan." << endl;
}

void tambahRelasi(ListParent LP, ListChild LC, ListRelasi &LR) {
    if (LP.firstParent == Nil || LC.firstChild == Nil) {
        cout << "Gagal: Data peserta atau kejuaraan masih kosong." << endl;
        return;
    }
    adrParent P = searchParent(LP, inputStr("Masukkan ID Peserta    : "));
    adrChild C = searchChild(LC, inputStr("Masukkan ID Kejuaraan  : "));
    if (P == Nil || C == Nil) {
        cout << "Gagal: ID Peserta atau ID Kejuaraan tidak ditemukan." << endl;
        return;
    }
    if (searchRelasi(LR, P, C) != Nil) {
        cout << "Gagal: Peserta sudah terdaftar pada kejuaraan tersebut." << endl;
        return;
    }
    insertAfterRelasi(LR, LR.firstRelasi, alokasiRelasi(P, C));
    cout << P->info.namaPeserta << " berhasil didaftarkan ke " << C->info.namaKejuaraan << "." << endl;
}

void showAllPesertaKejuaraan(ListParent LP, ListRelasi LR) {
    cetakJudul("DAFTAR SELURUH PESERTA DAN KEJUARAANNYA", LM);
    if (LP.firstParent == Nil) {
        cout << "Data peserta masih kosong." << endl;
        return;
    }
    int no = 0;
    adrParent P = LP.firstParent;
    while (P != Nil) {
        garisKartu();
        kartuPeserta(++no, P);
        daftarKejuaraan(LR, P);
        P = P->next;
    }
    garisKartu();
}

void showPesertaByKejuaraan(ListChild LC, ListRelasi LR) {
    cetakJudul("PESERTA BERDASARKAN KEJUARAAN", LM);
    if (LC.firstChild == Nil) {
        cout << "Data kejuaraan masih kosong." << endl;
        return;
    }
    adrChild C = searchChild(LC, inputStr("Masukkan ID Kejuaraan : "));
    if (C == Nil) {
        cout << "Kejuaraan tidak ditemukan." << endl;
        return;
    }
    garisKartu();
    kartuKejuaraan(1, C);
    daftarPeserta(LR, C);
    garisKartu();
}

void showKejuaraanByPeserta(ListParent LP, ListRelasi LR) {
    cetakJudul("KEJUARAAN BERDASARKAN PESERTA", LM);
    if (LP.firstParent == Nil) {
        cout << "Data peserta masih kosong." << endl;
        return;
    }
    adrParent P = searchParent(LP, inputStr("Masukkan ID Peserta : "));
    if (P == Nil) {
        cout << "Peserta tidak ditemukan." << endl;
        return;
    }
    garisKartu();
    kartuPeserta(1, P);
    daftarKejuaraan(LR, P);
    garisKartu();
}

void showStatistik(ListParent LP, ListChild LC, ListRelasi LR) {
    cetakJudul("STATISTIK KEJUARAAN DAN PESERTA", LM);
    cout << "\n>> KEJUARAAN PALING DIMINATI" << endl;
    if (LC.firstChild == Nil) {
        cout << "Data kejuaraan masih kosong." << endl;
    } else {
        int maks = -1;
        adrChild C = LC.firstChild;
        while (C != Nil) {
            int n = hitungRelasi(LR, Nil, C);
            if (n > maks) {
                maks = n;
            }
            C = C->next;
        }
        if (maks == 0) {
            cout << "Belum ada peserta yang terdaftar pada kejuaraan mana pun." << endl;
        } else {
            int no = 0;
            C = LC.firstChild;
            while (C != Nil) {
                if (hitungRelasi(LR, Nil, C) == maks) {
                    garisKartu();
                    kartuKejuaraan(++no, C);
                    daftarPeserta(LR, C);
                }
                C = C->next;
            }
            garisKartu();
        }
    }

    cout << "\n>> PESERTA DENGAN KEIKUTSERTAAN PALING SEDIKIT" << endl;
    if (LP.firstParent == Nil) {
        cout << "Data peserta masih kosong." << endl;
    } else {
        int mins = -1;
        adrParent P = LP.firstParent;
        while (P != Nil) {
            int n = hitungRelasi(LR, P, Nil);
            if (mins == -1 || n < mins) {
                mins = n;
            }
            P = P->next;
        }
        int no = 0;
        P = LP.firstParent;
        while (P != Nil) {
            if (hitungRelasi(LR, P, Nil) == mins) {
                garisKartu();
                kartuPeserta(++no, P);
                daftarKejuaraan(LR, P);
            }
            P = P->next;
        }
        garisKartu();
    }
}