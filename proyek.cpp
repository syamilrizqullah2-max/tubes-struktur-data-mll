#include "mll.h"

/* ============================================================
   BAGIAN SYAMIL - FINAL (100%)
   1. Insert data proyek
   2. Find data proyek
   3. Show all data di List Proyek
   4. Insert data relasi proyek-developer
   5. Find data relasi proyek-developer
   6. Delete data relasi proyek-developer
   7. Delete data proyek
   8. Show data developer dari proyek tertentu
   9. Show setiap data proyek beserta data developer yang berelasi
  10. Count relasi dari setiap elemen proyek
   ============================================================ */

void createListProyek(ListProyek &L) {
    L.first = NULL;
}

adrProyek alokasiProyek(InfoProyek x) {
    adrProyek P = new ElmProyek;
    P->info = x;
    P->next = NULL;
    P->firstRelasi = NULL;   // proyek baru belum punya relasi
    return P;
}

// Insert last: proyek baru jadi elemen terakhir
void insertLastProyek(ListProyek &L, adrProyek P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrProyek Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

// Mengembalikan alamat proyek, atau NULL jika tidak ditemukan
adrProyek findProyek(ListProyek L, string kodeProyek) {
    adrProyek P = L.first;
    while (P != NULL) {
        if (P->info.kodeProyek == kodeProyek) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

// Hapus semua node relasi milik proyek dulu (developer TIDAK ikut terhapus),
// baru proyeknya dilepas dari List Proyek.
bool deleteProyek(ListProyek &L, string kodeProyek) {
    adrProyek P = L.first;
    adrProyek prev = NULL;
    while (P != NULL && P->info.kodeProyek != kodeProyek) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) {
        return false;   // proyek tidak ditemukan
    }

    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        adrRelasi hapus = R;
        R = R->next;
        delete hapus;
    }

    if (prev == NULL) {
        L.first = P->next;      // hapus elemen pertama
    } else {
        prev->next = P->next;   // hapus elemen tengah/akhir
    }
    delete P;
    return true;
}

void printProyek(adrProyek P) {
    cout << P->info.kodeProyek << " | " << P->info.namaProyek
         << " | " << P->info.bahasaUtama << " | "
         << P->info.durasiHari << " hari" << endl;
}

void showAllProyek(ListProyek L) {
    if (L.first == NULL) {
        cout << "List proyek kosong." << endl;
        return;
    }
    adrProyek P = L.first;
    while (P != NULL) {
        printProyek(P);
        P = P->next;
    }
}

adrRelasi alokasiRelasi(adrDeveloper D) {
    adrRelasi R = new ElmRelasi;
    R->child = D;
    R->next = NULL;
    return R;
}

// Cek apakah di sub-list proyek P ada relasi ke developer idDev.
// Mengembalikan alamat node relasi, atau NULL jika tidak ada.
adrRelasi findRelasi(adrProyek P, string idDev) {
    if (P == NULL) {
        return NULL;
    }
    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        if (R->child->info.idDev == idDev) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

// Tambah relasi proyek-developer pada sub-list relasi milik proyek (insert last).
// Gagal jika proyek/developer tidak ada atau relasinya sudah ada.
bool insertRelasi(ListProyek &LP, ListDeveloper LD, string kodeProyek, string idDev) {
    adrProyek P = findProyek(LP, kodeProyek);
    adrDeveloper D = findDeveloper(LD, idDev);
    if (P == NULL || D == NULL) {
        return false;
    }

    // Telusuri sub-list: cek relasi ganda sekaligus cari node terakhir
    adrRelasi Q = P->firstRelasi;
    adrRelasi last = NULL;
    while (Q != NULL) {
        if (Q->child == D) {
            return false;   // relasi sudah ada
        }
        last = Q;
        Q = Q->next;
    }

    adrRelasi R = alokasiRelasi(D);
    if (last == NULL) {
        P->firstRelasi = R;   // sub-list masih kosong
    } else {
        last->next = R;
    }
    return true;
}

// Hapus relasi antara proyek dan developer tertentu (developer tetap ada)
bool deleteRelasi(ListProyek &LP, string kodeProyek, string idDev) {
    adrProyek P = findProyek(LP, kodeProyek);
    if (P == NULL) {
        return false;
    }

    adrRelasi R = P->firstRelasi;
    adrRelasi prev = NULL;
    while (R != NULL && R->child->info.idDev != idDev) {
        prev = R;
        R = R->next;
    }
    if (R == NULL) {
        return false;   // relasi tidak ditemukan
    }

    if (prev == NULL) {
        P->firstRelasi = R->next;
    } else {
        prev->next = R->next;
    }
    delete R;
    return true;
}

void showDeveloperDariProyek(ListProyek LP, string kodeProyek) {
    adrProyek P = findProyek(LP, kodeProyek);
    if (P == NULL) {
        cout << "Proyek " << kodeProyek << " tidak ditemukan." << endl;
        return;
    }
    cout << "Developer pada proyek " << P->info.kodeProyek
         << " (" << P->info.namaProyek << "):" << endl;
    if (P->firstRelasi == NULL) {
        cout << "  (belum ada developer)" << endl;
        return;
    }
    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        cout << "  - ";
        printDeveloper(R->child);
        R = R->next;
    }
}

void showSemuaProyekBesertaDeveloper(ListProyek LP) {
    if (LP.first == NULL) {
        cout << "List proyek kosong." << endl;
        return;
    }
    adrProyek P = LP.first;
    while (P != NULL) {
        printProyek(P);
        if (P->firstRelasi == NULL) {
            cout << "  (belum ada developer)" << endl;
        } else {
            adrRelasi R = P->firstRelasi;
            while (R != NULL) {
                cout << "  - ";
                printDeveloper(R->child);
                R = R->next;
            }
        }
        P = P->next;
    }
}

int countRelasiProyek(adrProyek P) {
    int jumlah = 0;
    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        jumlah++;
        R = R->next;
    }
    return jumlah;
}

void showCountRelasiSetiapProyek(ListProyek LP) {
    adrProyek P = LP.first;
    while (P != NULL) {
        cout << P->info.kodeProyek << " (" << P->info.namaProyek << "): "
             << countRelasiProyek(P) << " developer" << endl;
        P = P->next;
    }
}
