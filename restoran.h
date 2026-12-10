#ifndef RESTORAN_H_INCLUDED
#define RESTORAN_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

/* ===== Tipe bentukan (info element) ===== */
struct Cabang {
    string idCabang, nama, kota, manajer;
    int jumlahMenuAktif;
};

struct Menu {
    string idMenu, nama, kategori;
    int harga;
};

/* ===== Pointer ===== */
typedef struct ElmMenu *adrMenu;
typedef struct ElmRelasi *adrRelasi;
typedef struct ElmCabang *adrCabang;

/* Child: Singly Linked List */
struct ElmMenu {
    Menu info;
    adrMenu next;
};

/* Relasi: Singly Linked List, berada di dalam parent, menunjuk child
   dan menyimpan info khusus pasangan cabang-menu */
struct ElmRelasi {
    adrMenu child;
    int hargaLokal;     // harga jual menu di cabang ini
    int stok;           // stok menu di cabang ini
    string status;      // "Tersedia" jika stok > 0, "Habis" jika stok = 0
    adrRelasi next;
};

/* Parent: Doubly Linked List, menyimpan first list relasi */
struct ElmCabang {
    Cabang info;
    adrCabang next, prev;
    adrRelasi firstRelasi;
};

struct ListCabang {
    adrCabang first, last;
};

struct ListMenu {
    adrMenu first;
};

/* ===== Create & alokasi ===== */
void createListCabang(ListCabang &LC);
void createListMenu(ListMenu &LM);
adrCabang alokasiCabang(Cabang x);
adrMenu alokasiMenu(Menu x);
adrRelasi alokasiRelasi(adrMenu m, int hargaLokal, int stok);

/* ===== (a) (b) Insert parent & child ===== */
void insertLastCabang(ListCabang &LC, adrCabang P);
void insertLastMenu(ListMenu &LM, adrMenu P);

/* ===== (g) (h) Find parent & child ===== */
adrCabang findCabang(ListCabang LC, string idCabang);
adrMenu findMenu(ListMenu LM, string idMenu);

/* ===== (c) Insert relasi ===== */
adrRelasi findRelasi(adrCabang P, adrMenu M);   // dipakai cek duplikat (dan fitur i)
bool insertRelasi(ListCabang &LC, ListMenu LM, string idCabang, string idMenu,
                  int hargaLokal, int stok);

/* ===== (d) (e) (f) Delete parent, child & relasi ===== */
bool hapusRelasi(adrCabang P, adrMenu M);       // lepas & hapus relasi menu M dari cabang P
bool deleteCabang(ListCabang &LC, string idCabang);
bool deleteMenu(ListCabang &LC, ListMenu &LM, string idMenu);
bool deleteRelasi(ListCabang &LC, ListMenu LM, string idCabang, string idMenu);

/* ===== (j) (k) (l) Show ===== */
void showAllCabang(ListCabang LC);
void showAllMenu(ListMenu LM);
void showMenuDariCabang(ListCabang LC, string idCabang);

/* ===== (i) Find relasi ===== */
void cekMenuDiCabang(ListCabang LC, ListMenu LM, string idCabang, string idMenu);

/* ===== (m) (n) (o) Show gabungan ===== */
void showCabangBesertaMenu(ListCabang LC);
void showMenuBesertaCabang(ListCabang LC, ListMenu LM);
void showCabangDariMenu(ListCabang LC, ListMenu LM, string idMenu);

#endif
