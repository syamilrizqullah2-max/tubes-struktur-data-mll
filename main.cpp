#include <cstdlib>
#include "mll.h"

/* Menu utama (integrasi semua fungsi).
   Struktur menu:
     1. Insert  -> proyek / developer / relasi
     2. Delete  -> proyek / developer / relasi
     3. Find    -> proyek / developer / relasi
     4. Show    -> semua jenis tampilan
     5. Count   -> semua jenis hitungan
     6. Edit relasi
     7. Isi data contoh
     0. Keluar
*/

/* ===================== HELPER INPUT ===================== */

string baca(string label) {
    cout << label;
    string s;
    getline(cin, s);
    return s;
}

int bacaInt(string label) {
    return atoi(baca(label).c_str());
}

/* ===================== HELPER TAMPILAN ===================== */

void garis() {
    cout << "=======================================================" << endl;
}

void judulMenu(string judul) {
    cout << endl;
    garis();
    cout << " " << judul << endl;
    garis();
}

/* ===================== DATA CONTOH ===================== */

void isiDataContoh(ListProyek &LP, ListDeveloper &LD) {
    insertLastProyek(LP, alokasiProyek({"P01", "SiAkad", "Java", 120}));
    insertLastProyek(LP, alokasiProyek({"P02", "WebToko", "PHP", 90}));
    insertLastProyek(LP, alokasiProyek({"P03", "ChatBot", "Python", 60}));
    insertLastProyek(LP, alokasiProyek({"P04", "GameEdu", "C++", 45}));
    insertLastDeveloper(LD, alokasiDeveloper({"D01", "Andi", "Backend", 3}));
    insertLastDeveloper(LD, alokasiDeveloper({"D02", "Budi", "Frontend", 2}));
    insertLastDeveloper(LD, alokasiDeveloper({"D03", "Citra", "Data", 4}));
    insertLastDeveloper(LD, alokasiDeveloper({"D04", "Dewi", "Security", 5}));
    insertRelasi(LP, LD, "P01", "D02");
    insertRelasi(LP, LD, "P01", "D01");
    insertRelasi(LP, LD, "P02", "D03");
    insertRelasi(LP, LD, "P02", "D02");
    insertRelasi(LP, LD, "P03", "D03");
    cout << "Data contoh dimasukkan." << endl;
}

/* ===================== AKSI: INSERT ===================== */

void aksiInsertProyek(ListProyek &LP) {
    InfoProyek x;
    x.kodeProyek = baca("Kode proyek   : ");
    if (findProyek(LP, x.kodeProyek) != NULL) {
        cout << "Kode proyek sudah ada." << endl;
        return;
    }
    x.namaProyek = baca("Nama proyek   : ");
    x.bahasaUtama = baca("Bahasa utama  : ");
    x.durasiHari = bacaInt("Durasi (hari) : ");
    insertLastProyek(LP, alokasiProyek(x));
    cout << "Proyek ditambahkan." << endl;
}

void aksiInsertDeveloper(ListDeveloper &LD) {
    InfoDeveloper x;
    x.idDev = baca("ID developer      : ");
    if (findDeveloper(LD, x.idDev) != NULL) {
        cout << "ID developer sudah ada." << endl;
        return;
    }
    x.namaDev = baca("Nama developer    : ");
    x.spesialisasi = baca("Spesialisasi      : ");
    x.tahunPengalaman = bacaInt("Tahun pengalaman  : ");
    insertLastDeveloper(LD, alokasiDeveloper(x));
    cout << "Developer ditambahkan." << endl;
}

void aksiInsertRelasi(ListProyek &LP, ListDeveloper &LD) {
    string kp = baca("Kode proyek : ");
    string id = baca("ID developer: ");
    cout << (insertRelasi(LP, LD, kp, id) ? "Relasi ditambahkan."
             : "Gagal (data tidak ada / relasi sudah ada).") << endl;
}

/* ===================== AKSI: DELETE ===================== */

void aksiDeleteProyek(ListProyek &LP) {
    cout << (deleteProyek(LP, baca("Kode proyek : ")) ? "Proyek dihapus."
             : "Proyek tidak ditemukan.") << endl;
}

void aksiDeleteDeveloper(ListDeveloper &LD, ListProyek &LP) {
    cout << (deleteDeveloper(LD, LP, baca("ID developer: ")) ? "Developer dihapus."
             : "Developer tidak ditemukan.") << endl;
}

void aksiDeleteRelasi(ListProyek &LP) {
    string kp = baca("Kode proyek : ");
    string id = baca("ID developer: ");
    cout << (deleteRelasi(LP, kp, id) ? "Relasi dihapus."
             : "Relasi tidak ditemukan.") << endl;
}

/* ===================== AKSI: FIND ===================== */

void aksiFindProyek(ListProyek &LP) {
    adrProyek P = findProyek(LP, baca("Kode proyek : "));
    if (P != NULL) printProyek(P); else cout << "Tidak ditemukan." << endl;
}

void aksiFindDeveloper(ListDeveloper &LD) {
    adrDeveloper D = findDeveloper(LD, baca("ID developer: "));
    if (D != NULL) printDeveloper(D); else cout << "Tidak ditemukan." << endl;
}

void aksiFindRelasi(ListProyek &LP) {
    string kp = baca("Kode proyek : ");
    string id = baca("ID developer: ");
    cout << (findRelasi(findProyek(LP, kp), id) != NULL ? "Relasi ADA."
             : "Relasi TIDAK ada.") << endl;
}

/* ===================== AKSI: COUNT ===================== */

void aksiCountRelasiDeveloper(ListDeveloper &LD, ListProyek &LP) {
    string id = baca("ID developer: ");
    if (findDeveloper(LD, id) == NULL) {
        cout << "Developer tidak ditemukan." << endl;
    } else {
        cout << "Developer " << id << " punya "
             << countRelasiDeveloper(LP, id) << " relasi." << endl;
    }
}

/* ===================== AKSI: EDIT ===================== */

void aksiEditRelasi(ListProyek &LP, ListDeveloper &LD) {
    string kp = baca("Kode proyek        : ");
    string lama = baca("ID developer lama  : ");
    string baru = baca("ID developer baru  : ");
    cout << (editRelasi(LP, LD, kp, lama, baru) ? "Relasi diubah."
             : "Gagal (data tidak ada / developer baru sudah terhubung).") << endl;
}

/* ===================== SUBMENU ===================== */

void menuInsert(ListProyek &LP, ListDeveloper &LD) {
    int pilih = -1;
    while (pilih != 0) {
        judulMenu("MENU INSERT");
        cout << " 1. Insert proyek" << endl;
        cout << " 2. Insert developer" << endl;
        cout << " 3. Insert relasi proyek-developer" << endl;
        cout << " 0. Kembali" << endl;
        pilih = bacaInt("Pilih menu: ");
        cout << endl;

        if (pilih == 1)      aksiInsertProyek(LP);
        else if (pilih == 2) aksiInsertDeveloper(LD);
        else if (pilih == 3) aksiInsertRelasi(LP, LD);
        else if (pilih != 0) cout << "Menu tidak valid." << endl;
    }
}

void menuDelete(ListProyek &LP, ListDeveloper &LD) {
    int pilih = -1;
    while (pilih != 0) {
        judulMenu("MENU DELETE");
        cout << " 1. Delete proyek" << endl;
        cout << " 2. Delete developer" << endl;
        cout << " 3. Delete relasi proyek-developer" << endl;
        cout << " 0. Kembali" << endl;
        pilih = bacaInt("Pilih menu: ");
        cout << endl;

        if (pilih == 1)      aksiDeleteProyek(LP);
        else if (pilih == 2) aksiDeleteDeveloper(LD, LP);
        else if (pilih == 3) aksiDeleteRelasi(LP);
        else if (pilih != 0) cout << "Menu tidak valid." << endl;
    }
}

void menuFind(ListProyek &LP, ListDeveloper &LD) {
    int pilih = -1;
    while (pilih != 0) {
        judulMenu("MENU FIND");
        cout << " 1. Find proyek" << endl;
        cout << " 2. Find developer" << endl;
        cout << " 3. Find relasi proyek-developer" << endl;
        cout << " 0. Kembali" << endl;
        pilih = bacaInt("Pilih menu: ");
        cout << endl;

        if (pilih == 1)      aksiFindProyek(LP);
        else if (pilih == 2) aksiFindDeveloper(LD);
        else if (pilih == 3) aksiFindRelasi(LP);
        else if (pilih != 0) cout << "Menu tidak valid." << endl;
    }
}

void menuShow(ListProyek &LP, ListDeveloper &LD) {
    int pilih = -1;
    while (pilih != 0) {
        judulMenu("MENU SHOW");
        cout << " 1. Show all proyek" << endl;
        cout << " 2. Show all developer" << endl;
        cout << " 3. Show developer dari proyek tertentu" << endl;
        cout << " 4. Show setiap proyek beserta developernya" << endl;
        cout << " 5. Show setiap developer beserta proyeknya" << endl;
        cout << " 6. Show proyek yang berelasi dengan developer tertentu" << endl;
        cout << " 0. Kembali" << endl;
        pilih = bacaInt("Pilih menu: ");
        cout << endl;

        if (pilih == 1)      showAllProyek(LP);
        else if (pilih == 2) showAllDeveloper(LD);
        else if (pilih == 3) showDeveloperDariProyek(LP, baca("Kode proyek : "));
        else if (pilih == 4) showSemuaProyekBesertaDeveloper(LP);
        else if (pilih == 5) showSemuaDeveloperBesertaProyek(LD, LP);
        else if (pilih == 6) showProyekDariDeveloper(LD, LP, baca("ID developer: "));
        else if (pilih != 0) cout << "Menu tidak valid." << endl;
    }
}

void menuCount(ListProyek &LP, ListDeveloper &LD) {
    int pilih = -1;
    while (pilih != 0) {
        judulMenu("MENU COUNT");
        cout << " 1. Count relasi setiap proyek" << endl;
        cout << " 2. Count relasi developer tertentu" << endl;
        cout << " 3. Count developer tanpa relasi" << endl;
        cout << " 0. Kembali" << endl;
        pilih = bacaInt("Pilih menu: ");
        cout << endl;

        if (pilih == 1)      showCountRelasiSetiapProyek(LP);
        else if (pilih == 2) aksiCountRelasiDeveloper(LD, LP);
        else if (pilih == 3) cout << "Developer tanpa relasi: "
                                  << countDeveloperTanpaRelasi(LD, LP) << endl;
        else if (pilih != 0) cout << "Menu tidak valid." << endl;
    }
}

/* ===================== MENU UTAMA ===================== */

void tampilMenuUtama() {
    judulMenu("SISTEM PENDATAAN PROYEK & DEVELOPER");
    cout << " 1. Insert" << endl;
    cout << " 2. Delete" << endl;
    cout << " 3. Find" << endl;
    cout << " 4. Show" << endl;
    cout << " 5. Count" << endl;
    cout << " 6. Edit relasi (ganti developer dari proyek)" << endl;
    cout << " 7. Isi data contoh" << endl;
    cout << " 0. Keluar" << endl;
}

int main() {
    ListProyek LP;
    ListDeveloper LD;
    createListProyek(LP);
    createListDeveloper(LD);

    int pilih = -1;
    while (pilih != 0) {
        tampilMenuUtama();
        pilih = bacaInt("Pilih menu: ");
        cout << endl;

        if (pilih == 1)      menuInsert(LP, LD);
        else if (pilih == 2) menuDelete(LP, LD);
        else if (pilih == 3) menuFind(LP, LD);
        else if (pilih == 4) menuShow(LP, LD);
        else if (pilih == 5) menuCount(LP, LD);
        else if (pilih == 6) aksiEditRelasi(LP, LD);
        else if (pilih == 7) isiDataContoh(LP, LD);
        else if (pilih != 0) cout << "Menu tidak valid." << endl;
    }
    cout << "Program selesai." << endl;
    return 0;
}
