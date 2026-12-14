#include "kejuaraan.h"

int main() {
    ListParent LP;
    ListChild LC;
    ListRelasi LR;

    createListParent(LP);
    createListChild(LC);
    createListRelasi(LR);

    Peserta dataP1;
    dataP1.idPeserta = "108092500027";
    dataP1.namaPeserta = "Esya Firman Febriansah";
    dataP1.asalInstansi = "Telkom University Surabaya";
    dataP1.usia = 19;
    adrParent P1 = alokasiParent(dataP1);

    Peserta dataP2;
    dataP2.idPeserta = "108092500015";
    dataP2.namaPeserta = "Amalia Khansa Kamini";
    dataP2.asalInstansi = "Telkom University Surabaya";
    dataP2.usia = 19;
    adrParent P2 = alokasiParent(dataP2);

    insertFirstParent(LP, P1);
    insertFirstParent(LP, P2);

    Kejuaraan dataC1;
    dataC1.idKejuaraan = "K01";
    dataC1.namaKejuaraan = "Capture The Flag (CTF)";
    dataC1.kategori = "Keamanan Siber";
    dataC1.tahun = 2026;
    adrChild C1 = alokasiChild(dataC1);

    Kejuaraan dataC2;
    dataC2.idKejuaraan = "K02";
    dataC2.namaKejuaraan = "UI/UX Design Challenge";
    dataC2.kategori = "Desain & Kreatif";
    dataC2.tahun = 2026;
    adrChild C2 = alokasiChild(dataC2);

    insertLastChild(LC, C1);
    insertLastChild(LC, C2);

    insertAfterRelasi(LR, LR.firstRelasi, alokasiRelasi(P1, C1));
    insertAfterRelasi(LR, LR.firstRelasi, alokasiRelasi(P1, C2));
    insertAfterRelasi(LR, LR.firstRelasi, alokasiRelasi(P2, C2));

    int pilihan;
    string idTarget;

    do {
        tampilMenu();

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = -1;
        } else {
            cin.ignore(1000, '\n');
        }
        cout << endl;

        switch (pilihan) {
            case 1: tambahPeserta(LP); break;
            case 2: tambahKejuaraan(LC); break;
            case 3: tambahRelasi(LP, LC, LR); break;
            case 4:
                cout << "Masukkan ID Peserta yang akan dihapus : ";
                getline(cin >> ws, idTarget);
                deleteParent(LP, LR, idTarget);
                break;
            case 5:
                cout << "Masukkan ID Kejuaraan yang akan dihapus : ";
                getline(cin >> ws, idTarget);
                deleteChild(LC, LR, idTarget);
                break;
            case 6: showAllPesertaKejuaraan(LP, LR); break;
            case 7: showPesertaByKejuaraan(LC, LR); break;
            case 8: showKejuaraanByPeserta(LP, LR); break;
            case 9: showStatistik(LP, LC, LR); break;
            case 0: cout << "Program selesai. Terima kasih." << endl; break;
            default: cout << "Pilihan menu tidak valid." << endl;
        }
        if (pilihan != 0) jeda();
    } while (pilihan != 0);

    return 0;
}