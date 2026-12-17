#include "mll.h"

/* ============================================================
   BAGIAN BINTANG - FINAL (100%)
   1. Insert data developer
   2. Find data developer
   3. Show all data di List Developer
   4. Count relasi yang dimiliki oleh developer tertentu
   5. Count elemen developer yang tidak memiliki relasi
   6. Show data proyek yang berelasi dengan developer tertentu
   7. Show setiap data developer beserta data proyeknya (10 poin)
   8. Edit relasi / mengganti developer dari proyek tertentu
   9. Delete data developer
   ============================================================ */

void createListDeveloper(ListDeveloper &L) {
    L.first = NULL;
}

adrDeveloper alokasiDeveloper(InfoDeveloper x) {
    adrDeveloper D = new ElmDeveloper;
    D->info = x;
    D->next = NULL;
    return D;
}

// Insert last: developer baru jadi elemen terakhir
void insertLastDeveloper(ListDeveloper &L, adrDeveloper D) {
    if (L.first == NULL) {
        L.first = D;
    } else {
        adrDeveloper Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = D;
    }
}

// Mengembalikan alamat developer, atau NULL jika tidak ditemukan
adrDeveloper findDeveloper(ListDeveloper L, string idDev) {
    adrDeveloper D = L.first;
    while (D != NULL) {
        if (D->info.idDev == idDev) {
            return D;
        }
        D = D->next;
    }
    return NULL;
}

void printDeveloper(adrDeveloper D) {
    cout << D->info.idDev << " | " << D->info.namaDev << " | "
         << D->info.spesialisasi << " | "
         << D->info.tahunPengalaman << " tahun" << endl;
}

void showAllDeveloper(ListDeveloper L) {
    if (L.first == NULL) {
        cout << "List developer kosong." << endl;
        return;
    }
    adrDeveloper D = L.first;
    while (D != NULL) {
        printDeveloper(D);
        D = D->next;
    }
}

// Hitung berapa kali developer idDev muncul di seluruh sub-list relasi
int countRelasiDeveloper(ListProyek LP, string idDev) {
    int jumlah = 0;
    adrProyek P = LP.first;
    while (P != NULL) {
        adrRelasi R = P->firstRelasi;
        while (R != NULL) {
            if (R->child->info.idDev == idDev) {
                jumlah++;
            }
            R = R->next;
        }
        P = P->next;
    }
    return jumlah;
}

// Jumlah developer yang tidak ditunjuk oleh relasi mana pun
int countDeveloperTanpaRelasi(ListDeveloper LD, ListProyek LP) {
    int jumlah = 0;
    adrDeveloper D = LD.first;
    while (D != NULL) {
        if (countRelasiDeveloper(LP, D->info.idDev) == 0) {
            jumlah++;
        }
        D = D->next;
    }
    return jumlah;
}

void showProyekDariDeveloper(ListDeveloper LD, ListProyek LP, string idDev) {
    adrDeveloper D = findDeveloper(LD, idDev);
    if (D == NULL) {
        cout << "Developer " << idDev << " tidak ditemukan." << endl;
        return;
    }
    cout << "Proyek milik developer " << D->info.idDev
         << " (" << D->info.namaDev << "):" << endl;
    bool ada = false;
    adrProyek P = LP.first;
    while (P != NULL) {
        if (findRelasi(P, idDev) != NULL) {
            cout << "  - ";
            printProyek(P);
            ada = true;
        }
        P = P->next;
    }
    if (!ada) {
        cout << "  (belum punya proyek)" << endl;
    }
}

// 10 poin: tiap developer ditampilkan beserta semua proyeknya
void showSemuaDeveloperBesertaProyek(ListDeveloper LD, ListProyek LP) {
    if (LD.first == NULL) {
        cout << "List developer kosong." << endl;
        return;
    }
    adrDeveloper D = LD.first;
    while (D != NULL) {
        printDeveloper(D);
        bool ada = false;
        adrProyek P = LP.first;
        while (P != NULL) {
            if (findRelasi(P, D->info.idDev) != NULL) {
                cout << "  - ";
                printProyek(P);
                ada = true;
            }
            P = P->next;
        }
        if (!ada) {
            cout << "  (belum punya proyek)" << endl;
        }
        D = D->next;
    }
}

// Ganti developer lama pada proyek tertentu dengan developer baru:
// cukup ubah pointer child pada node relasi yang bersangkutan.
bool editRelasi(ListProyek &LP, ListDeveloper LD, string kodeProyek,
                string idDevLama, string idDevBaru) {
    adrProyek P = findProyek(LP, kodeProyek);
    if (P == NULL) {
        return false;
    }
    adrRelasi R = findRelasi(P, idDevLama);
    adrDeveloper Dbaru = findDeveloper(LD, idDevBaru);
    if (R == NULL || Dbaru == NULL) {
        return false;   // relasi lama atau developer baru tidak ada
    }
    if (findRelasi(P, idDevBaru) != NULL) {
        return false;   // developer baru sudah terhubung ke proyek ini
    }
    R->child = Dbaru;
    return true;
}

// Hapus dulu semua relasi yang menunjuk ke developer ini (di semua proyek),
// baru developer-nya dilepas dari List Developer.
bool deleteDeveloper(ListDeveloper &LD, ListProyek &LP, string idDev) {
    adrDeveloper D = LD.first;
    adrDeveloper prev = NULL;
    while (D != NULL && D->info.idDev != idDev) {
        prev = D;
        D = D->next;
    }
    if (D == NULL) {
        return false;   // developer tidak ditemukan
    }

    adrProyek P = LP.first;
    while (P != NULL) {
        deleteRelasi(LP, P->info.kodeProyek, idDev);
        P = P->next;
    }

    if (prev == NULL) {
        LD.first = D->next;
    } else {
        prev->next = D->next;
    }
    delete D;
    return true;
}
