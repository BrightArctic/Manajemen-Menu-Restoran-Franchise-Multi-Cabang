#include "restoran.h"

void createListCabang(ListCabang &LC) {
    LC.first = NULL;
    LC.last = NULL;
}

void createListMenu(ListMenu &LM) {
    LM.first = NULL;
}

adrCabang alokasiCabang(Cabang x) {
    adrCabang P = new ElmCabang;
    P->info = x;
    P->info.jumlahMenuAktif = 0;
    P->next = NULL;
    P->prev = NULL;
    P->firstRelasi = NULL;
    return P;
}

adrMenu alokasiMenu(Menu x) {
    adrMenu P = new ElmMenu;
    P->info = x;
    P->next = NULL;
    return P;
}

adrRelasi alokasiRelasi(adrMenu m, int hargaLokal, int stok) {
    adrRelasi R = new ElmRelasi;
    R->child = m;
    R->hargaLokal = hargaLokal;
    R->stok = stok;
    if (stok > 0) {
        R->status = "Tersedia";
    } else {
        R->status = "Habis";
    }
    R->next = NULL;
    return R;
}

/* (a) insert last parent (DLL) */
void insertLastCabang(ListCabang &LC, adrCabang P) {
    if (LC.first == NULL) {
        LC.first = P;
        LC.last = P;
    } else {
        P->prev = LC.last;
        LC.last->next = P;
        LC.last = P;
    }
}

/* (b) insert last child (SLL) */
void insertLastMenu(ListMenu &LM, adrMenu P) {
    if (LM.first == NULL) {
        LM.first = P;
    } else {
        adrMenu Q = LM.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

/* (g) find parent */
adrCabang findCabang(ListCabang LC, string idCabang) {
    adrCabang P = LC.first;
    while (P != NULL && P->info.idCabang != idCabang) {
        P = P->next;
    }
    return P;
}

/* (h) find child */
adrMenu findMenu(ListMenu LM, string idMenu) {
    adrMenu P = LM.first;
    while (P != NULL && P->info.idMenu != idMenu) {
        P = P->next;
    }
    return P;
}

/* cari relasi menu M di dalam cabang P */
adrRelasi findRelasi(adrCabang P, adrMenu M) {
    adrRelasi R = P->firstRelasi;
    while (R != NULL && R->child != M) {
        R = R->next;
    }
    return R;
}

/* (c) insert relasi: menu ke cabang. return true jika berhasil */
bool insertRelasi(ListCabang &LC, ListMenu LM, string idCabang, string idMenu,
                  int hargaLokal, int stok) {
    adrCabang P = findCabang(LC, idCabang);
    adrMenu M = findMenu(LM, idMenu);
    if (P == NULL) {
        cout << "Cabang dengan ID " << idCabang << " tidak ditemukan." << endl;
        return false;
    }
    if (M == NULL) {
        cout << "Menu dengan ID " << idMenu << " tidak ditemukan." << endl;
        return false;
    }
    if (findRelasi(P, M) != NULL) {
        cout << "Relasi sudah ada (menu " << M->info.nama << " sudah dijual di "
             << P->info.nama << ")." << endl;
        return false;
    }
    adrRelasi R = alokasiRelasi(M, hargaLokal, stok);
    if (P->firstRelasi == NULL) {
        P->firstRelasi = R;
    } else {
        adrRelasi Q = P->firstRelasi;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = R;
    }
    P->info.jumlahMenuAktif++;
    cout << "Relasi berhasil: " << M->info.nama << " -> " << P->info.nama << endl;
    return true;
}

/* hapus relasi menu M dari cabang P (SLL). return true jika relasi ada dan terhapus */
bool hapusRelasi(adrCabang P, adrMenu M) {
    adrRelasi R = P->firstRelasi;
    adrRelasi prec = NULL;
    while (R != NULL && R->child != M) {
        prec = R;
        R = R->next;
    }
    if (R == NULL) {
        return false;
    }
    if (prec == NULL) {
        P->firstRelasi = R->next;
    } else {
        prec->next = R->next;
    }
    delete R;
    P->info.jumlahMenuAktif--;
    return true;
}

/* (d) delete parent (DLL) beserta seluruh relasinya. Data menu tidak ikut terhapus */
bool deleteCabang(ListCabang &LC, string idCabang) {
    adrCabang P = findCabang(LC, idCabang);
    if (P == NULL) {
        cout << "Cabang dengan ID " << idCabang << " tidak ditemukan." << endl;
        return false;
    }
    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        adrRelasi Q = R;
        R = R->next;
        delete Q;
    }
    if (P == LC.first && P == LC.last) {
        LC.first = NULL;
        LC.last = NULL;
    } else if (P == LC.first) {
        LC.first = P->next;
        LC.first->prev = NULL;
    } else if (P == LC.last) {
        LC.last = P->prev;
        LC.last->next = NULL;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }
    cout << "Cabang " << P->info.nama << " beserta relasinya berhasil dihapus." << endl;
    delete P;
    return true;
}

/* (e) delete child (SLL). Relasi ke menu ini di semua cabang ikut dihapus */
bool deleteMenu(ListCabang &LC, ListMenu &LM, string idMenu) {
    adrMenu M = findMenu(LM, idMenu);
    if (M == NULL) {
        cout << "Menu dengan ID " << idMenu << " tidak ditemukan." << endl;
        return false;
    }
    int jumlahRelasi = 0;
    adrCabang P = LC.first;
    while (P != NULL) {
        if (hapusRelasi(P, M)) {
            jumlahRelasi++;
        }
        P = P->next;
    }
    if (LM.first == M) {
        LM.first = M->next;
    } else {
        adrMenu prec = LM.first;
        while (prec->next != M) {
            prec = prec->next;
        }
        prec->next = M->next;
    }
    cout << "Menu " << M->info.nama << " berhasil dihapus (" << jumlahRelasi
         << " relasi ikut dihapus)." << endl;
    delete M;
    return true;
}

/* (f) delete relasi: menu tidak lagi dijual di cabang tersebut */
bool deleteRelasi(ListCabang &LC, ListMenu LM, string idCabang, string idMenu) {
    adrCabang P = findCabang(LC, idCabang);
    adrMenu M = findMenu(LM, idMenu);
    if (P == NULL) {
        cout << "Cabang dengan ID " << idCabang << " tidak ditemukan." << endl;
        return false;
    }
    if (M == NULL) {
        cout << "Menu dengan ID " << idMenu << " tidak ditemukan." << endl;
        return false;
    }
    if (!hapusRelasi(P, M)) {
        cout << "Relasi tidak ditemukan (menu " << M->info.nama << " tidak dijual di "
             << P->info.nama << ")." << endl;
        return false;
    }
    cout << "Relasi berhasil dihapus: " << M->info.nama << " -x- " << P->info.nama << endl;
    return true;
}

/* (j) show all parent */
void showAllCabang(ListCabang LC) {
    if (LC.first == NULL) {
        cout << "List cabang kosong." << endl;
        return;
    }
    adrCabang P = LC.first;
    int no = 1;
    while (P != NULL) {
        cout << no++ << ". [" << P->info.idCabang << "] " << P->info.nama
             << " | Kota: " << P->info.kota
             << " | Manajer: " << P->info.manajer
             << " | Menu aktif: " << P->info.jumlahMenuAktif << endl;
        P = P->next;
    }
}

/* (k) show all child */
void showAllMenu(ListMenu LM) {
    if (LM.first == NULL) {
        cout << "List menu kosong." << endl;
        return;
    }
    adrMenu P = LM.first;
    int no = 1;
    while (P != NULL) {
        cout << no++ << ". [" << P->info.idMenu << "] " << P->info.nama
             << " | Kategori: " << P->info.kategori
             << " | Harga: Rp" << P->info.harga << endl;
        P = P->next;
    }
}

/* (l) show child dari parent tertentu */
void showMenuDariCabang(ListCabang LC, string idCabang) {
    adrCabang P = findCabang(LC, idCabang);
    if (P == NULL) {
        cout << "Cabang dengan ID " << idCabang << " tidak ditemukan." << endl;
        return;
    }
    cout << "Menu di cabang " << P->info.nama << " (" << P->info.kota << "):" << endl;
    if (P->firstRelasi == NULL) {
        cout << "  (belum ada menu)" << endl;
        return;
    }
    adrRelasi R = P->firstRelasi;
    int no = 1;
    while (R != NULL) {
        cout << "  " << no++ << ". [" << R->child->info.idMenu << "] "
             << R->child->info.nama << " | " << R->child->info.kategori
             << " | Harga lokal: Rp" << R->hargaLokal
             << " | Stok: " << R->stok << " | " << R->status << endl;
        R = R->next;
    }
}

/* (i) find relasi: cek apakah menu tertentu dijual di cabang tertentu */
void cekMenuDiCabang(ListCabang LC, ListMenu LM, string idCabang, string idMenu) {
    adrCabang P = findCabang(LC, idCabang);
    adrMenu M = findMenu(LM, idMenu);
    if (P == NULL) {
        cout << "Cabang dengan ID " << idCabang << " tidak ditemukan." << endl;
        return;
    }
    if (M == NULL) {
        cout << "Menu dengan ID " << idMenu << " tidak ditemukan." << endl;
        return;
    }
    adrRelasi R = findRelasi(P, M);
    if (R == NULL) {
        cout << M->info.nama << " TIDAK dijual di " << P->info.nama << "." << endl;
    } else {
        cout << M->info.nama << " dijual di " << P->info.nama
             << " | Harga lokal: Rp" << R->hargaLokal
             << " | Stok: " << R->stok << " | " << R->status << endl;
    }
}

/* (m) show setiap cabang beserta menu yang dijual di cabang tersebut */
void showCabangBesertaMenu(ListCabang LC) {
    if (LC.first == NULL) {
        cout << "List cabang kosong." << endl;
        return;
    }
    adrCabang P = LC.first;
    while (P != NULL) {
        cout << "[" << P->info.idCabang << "] " << P->info.nama
             << " (" << P->info.kota << ")" << endl;
        adrRelasi R = P->firstRelasi;
        if (R == NULL) {
            cout << "    (belum ada menu)" << endl;
        }
        while (R != NULL) {
            cout << "    - " << R->child->info.nama
                 << " | Rp" << R->hargaLokal
                 << " | Stok: " << R->stok << " | " << R->status << endl;
            R = R->next;
        }
        P = P->next;
    }
}

/* (n) show setiap menu beserta cabang yang menjualnya.
   Relasi hanya ada di sisi cabang, jadi untuk setiap menu
   seluruh list relasi di setiap cabang ditelusuri. */
void showMenuBesertaCabang(ListCabang LC, ListMenu LM) {
    if (LM.first == NULL) {
        cout << "List menu kosong." << endl;
        return;
    }
    adrMenu M = LM.first;
    while (M != NULL) {
        cout << "[" << M->info.idMenu << "] " << M->info.nama << endl;
        int jumlah = 0;
        adrCabang P = LC.first;
        while (P != NULL) {
            adrRelasi R = findRelasi(P, M);
            if (R != NULL) {
                cout << "    - " << P->info.nama
                     << " | Rp" << R->hargaLokal
                     << " | Stok: " << R->stok << " | " << R->status << endl;
                jumlah++;
            }
            P = P->next;
        }
        if (jumlah == 0) {
            cout << "    (belum dijual di cabang mana pun)" << endl;
        }
        M = M->next;
    }
}

/* (o) show cabang yang menjual menu tertentu */
void showCabangDariMenu(ListCabang LC, ListMenu LM, string idMenu) {
    adrMenu M = findMenu(LM, idMenu);
    if (M == NULL) {
        cout << "Menu dengan ID " << idMenu << " tidak ditemukan." << endl;
        return;
    }
    cout << "Cabang yang menjual " << M->info.nama << ":" << endl;
    int no = 1;
    adrCabang P = LC.first;
    while (P != NULL) {
        adrRelasi R = findRelasi(P, M);
        if (R != NULL) {
            cout << "  " << no++ << ". [" << P->info.idCabang << "] " << P->info.nama
                 << " | Rp" << R->hargaLokal
                 << " | Stok: " << R->stok << " | " << R->status << endl;
        }
        P = P->next;
    }
    if (no == 1) {
        cout << "  (belum dijual di cabang mana pun)" << endl;
    }
}
