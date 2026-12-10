#include "restoran.h"

/* data uji awal */
void isiDataAwal(ListCabang &LC, ListMenu &LM) {
    Cabang c[3] = {
        {"C01", "Resto Bandung", "Bandung", "Andi", 0},
        {"C02", "Resto Jakarta", "Jakarta", "Budi", 0},
        {"C03", "Resto Surabaya", "Surabaya", "Citra", 0}
    };
    Menu m[4] = {
        {"M01", "Nasi Goreng Spesial", "Makanan", 28000},
        {"M02", "Ayam Bakar Madu", "Makanan", 35000},
        {"M03", "Es Teh Manis", "Minuman", 8000},
        {"M04", "Kopi Susu", "Minuman", 18000}
    };
    for (int i = 0; i < 3; i++) insertLastCabang(LC, alokasiCabang(c[i]));
    for (int i = 0; i < 4; i++) insertLastMenu(LM, alokasiMenu(m[i]));
    insertRelasi(LC, LM, "C01", "M01", 30000, 15);
    insertRelasi(LC, LM, "C01", "M03", 9000, 40);
    insertRelasi(LC, LM, "C02", "M01", 28000, 0);
    insertRelasi(LC, LM, "C02", "M02", 38000, 12);
    insertRelasi(LC, LM, "C03", "M03", 8000, 50);
    insertRelasi(LC, LM, "C03", "M04", 20000, 20);
}

void tampilMenuUtama() {
    cout << "\n===== MANAJEMEN MENU RESTORAN FRANCHISE MULTI CABANG (MLL TIPE A) =====" << endl;
    cout << " 1. Tambah cabang" << endl;
    cout << " 2. Tambah menu" << endl;
    cout << " 3. Tambahkan menu ke cabang" << endl;
    cout << " 4. Cari cabang" << endl;
    cout << " 5. Cari menu" << endl;
    cout << " 6. Lihat semua cabang" << endl;
    cout << " 7. Lihat semua menu" << endl;
    cout << " 8. Lihat menu di cabang tertentu" << endl;
    cout << " 9. Hapus cabang" << endl;
    cout << "10. Hapus menu" << endl;
    cout << "11. Hapus menu dari cabang" << endl;
    cout << "12. Cek apakah menu tersedia di cabang" << endl;
    cout << "13. Lihat semua cabang beserta menunya" << endl;
    cout << "14. Lihat semua menu beserta cabang yang menjualnya" << endl;
    cout << "15. Lihat cabang yang menjual menu tertentu" << endl;
    cout << " 0. Keluar" << endl;
    cout << "Pilihan: ";
}

int main() {
    ListCabang LC;
    ListMenu LM;
    createListCabang(LC);
    createListMenu(LM);
    isiDataAwal(LC, LM);
    cout << "\n(data uji awal dimuat: 3 cabang, 4 menu, 6 relasi)" << endl;

    int pilih = -1;
    string id;
    while (pilih != 0) {
        tampilMenuUtama();
        if (!(cin >> pilih)) break;
        cin.ignore(1000, '\n');

        if (pilih == 1) {
            Cabang x;
            cout << "ID cabang   : "; getline(cin, x.idCabang);
            if (findCabang(LC, x.idCabang) != NULL) {
                cout << "ID sudah dipakai." << endl;
                continue;
            }
            cout << "Nama cabang : "; getline(cin, x.nama);
            cout << "Kota        : "; getline(cin, x.kota);
            cout << "Manajer     : "; getline(cin, x.manajer);
            insertLastCabang(LC, alokasiCabang(x));
            cout << "Cabang berhasil ditambahkan." << endl;
        } else if (pilih == 2) {
            Menu x;
            cout << "ID menu     : "; getline(cin, x.idMenu);
            if (findMenu(LM, x.idMenu) != NULL) {
                cout << "ID sudah dipakai." << endl;
                continue;
            }
            cout << "Nama menu   : "; getline(cin, x.nama);
            cout << "Kategori    : "; getline(cin, x.kategori);
            cout << "Harga       : "; cin >> x.harga; cin.ignore(1000, '\n');
            insertLastMenu(LM, alokasiMenu(x));
            cout << "Menu berhasil ditambahkan." << endl;
        } else if (pilih == 3) {
            string idC, idM;
            cout << "ID cabang   : "; getline(cin, idC);
            cout << "ID menu     : "; getline(cin, idM);
            int hargaLokal, stok;
            cout << "Harga lokal : "; cin >> hargaLokal;
            cout << "Stok        : "; cin >> stok; cin.ignore(1000, '\n');
            insertRelasi(LC, LM, idC, idM, hargaLokal, stok);
        } else if (pilih == 4) {
            cout << "ID cabang   : "; getline(cin, id);
            adrCabang P = findCabang(LC, id);
            if (P == NULL) cout << "Cabang tidak ditemukan." << endl;
            else cout << "Ditemukan: " << P->info.nama << " | " << P->info.kota
                      << " | Manajer: " << P->info.manajer
                      << " | Menu aktif: " << P->info.jumlahMenuAktif << endl;
        } else if (pilih == 5) {
            cout << "ID menu     : "; getline(cin, id);
            adrMenu P = findMenu(LM, id);
            if (P == NULL) cout << "Menu tidak ditemukan." << endl;
            else cout << "Ditemukan: " << P->info.nama << " | " << P->info.kategori
                      << " | Rp" << P->info.harga << endl;
        } else if (pilih == 6) {
            showAllCabang(LC);
        } else if (pilih == 7) {
            showAllMenu(LM);
        } else if (pilih == 8) {
            cout << "ID cabang   : "; getline(cin, id);
            showMenuDariCabang(LC, id);
        } else if (pilih == 9) {
            cout << "ID cabang   : "; getline(cin, id);
            deleteCabang(LC, id);
        } else if (pilih == 10) {
            cout << "ID menu     : "; getline(cin, id);
            deleteMenu(LC, LM, id);
        } else if (pilih == 11) {
            string idC, idM;
            cout << "ID cabang   : "; getline(cin, idC);
            cout << "ID menu     : "; getline(cin, idM);
            deleteRelasi(LC, LM, idC, idM);
        } else if (pilih == 12) {
            string idC, idM;
            cout << "ID cabang   : "; getline(cin, idC);
            cout << "ID menu     : "; getline(cin, idM);
            cekMenuDiCabang(LC, LM, idC, idM);
        } else if (pilih == 13) {
            showCabangBesertaMenu(LC);
        } else if (pilih == 14) {
            showMenuBesertaCabang(LC, LM);
        } else if (pilih == 15) {
            cout << "ID menu     : "; getline(cin, id);
            showCabangDariMenu(LC, LM, id);
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
    cout << "Program selesai." << endl;
    return 0;
}
