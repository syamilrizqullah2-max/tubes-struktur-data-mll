#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>
using namespace std;

/* ===================== TIPE BENTUKAN (INFO ELEMEN) ===================== */
struct InfoProyek {
    string kodeProyek;
    string namaProyek;
    string bahasaUtama;
    int durasiHari;
};

struct InfoDeveloper {
    string idDev;
    string namaDev;
    string spesialisasi;
    int tahunPengalaman;
};

/* ===================== POINTER ===================== */
typedef struct ElmProyek *adrProyek;
typedef struct ElmDeveloper *adrDeveloper;
typedef struct ElmRelasi *adrRelasi;

/* ===================== ELEMEN ===================== */
// Elemen relasi: menempel di proyek, menunjuk ke developer (child)
struct ElmRelasi {
    adrDeveloper child;
    adrRelasi next;
};

// Elemen parent: punya sub-list relasi (firstRelasi)
struct ElmProyek {
    InfoProyek info;
    adrProyek next;
    adrRelasi firstRelasi;
};

// Elemen child
struct ElmDeveloper {
    InfoDeveloper info;
    adrDeveloper next;
};

/* ===================== LIST ===================== */
struct ListProyek {
    adrProyek first;
};

struct ListDeveloper {
    adrDeveloper first;
};

/* ===================== FINAL: SYAMIL (proyek.cpp) =====================
   Insert proyek, Find proyek, Show all proyek, Insert relasi,
   Find relasi, Delete relasi, Delete proyek, Show developer dari proyek,
   Show setiap proyek beserta developer, Count relasi setiap proyek */
void createListProyek(ListProyek &L);
adrProyek alokasiProyek(InfoProyek x);
void insertLastProyek(ListProyek &L, adrProyek P);
adrProyek findProyek(ListProyek L, string kodeProyek);
bool deleteProyek(ListProyek &L, string kodeProyek);
void printProyek(adrProyek P);
void showAllProyek(ListProyek L);
adrRelasi alokasiRelasi(adrDeveloper D);
adrRelasi findRelasi(adrProyek P, string idDev);
bool insertRelasi(ListProyek &LP, ListDeveloper LD, string kodeProyek, string idDev);
bool deleteRelasi(ListProyek &LP, string kodeProyek, string idDev);
void showDeveloperDariProyek(ListProyek LP, string kodeProyek);
void showSemuaProyekBesertaDeveloper(ListProyek LP);
int countRelasiProyek(adrProyek P);
void showCountRelasiSetiapProyek(ListProyek LP);

/* ===================== FINAL: BINTANG (developer.cpp) =====================
   Insert developer, Find developer, Show all developer, Delete developer,
   Count relasi developer tertentu, Count developer tanpa relasi,
   Show proyek dari developer tertentu,
   Show setiap developer beserta proyeknya, Edit relasi */
void createListDeveloper(ListDeveloper &L);
adrDeveloper alokasiDeveloper(InfoDeveloper x);
void insertLastDeveloper(ListDeveloper &L, adrDeveloper D);
adrDeveloper findDeveloper(ListDeveloper L, string idDev);
void printDeveloper(adrDeveloper D);
void showAllDeveloper(ListDeveloper L);
bool deleteDeveloper(ListDeveloper &LD, ListProyek &LP, string idDev);
int countRelasiDeveloper(ListProyek LP, string idDev);
int countDeveloperTanpaRelasi(ListDeveloper LD, ListProyek LP);
void showProyekDariDeveloper(ListDeveloper LD, ListProyek LP, string idDev);
void showSemuaDeveloperBesertaProyek(ListDeveloper LD, ListProyek LP);
bool editRelasi(ListProyek &LP, ListDeveloper LD, string kodeProyek,
                string idDevLama, string idDevBaru);

#endif
