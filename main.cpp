#include <cstdlib>
#include "mll.h"

/* Menu utama (versi final): semua 19 spesifikasi terhubung di sini. */

string baca(string label) {
    cout << label;
    string s;
    getline(cin, s);
    return s;
}

int bacaInt(string label) {
    return atoi(baca(label).c_str());
}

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

void tampilMenu() {
    cout << endl;
    cout << "========= SISTEM PENDATAAN PROYEK & DEVELOPER =========" << endl;
    cout << " 1. Insert proyek" << endl;
    cout << " 2. Insert developer" << endl;
    cout << " 3. Insert relasi proyek-developer" << endl;
    cout << " 4. Delete proyek" << endl;
    cout << " 5. Delete developer" << endl;
    cout << " 6. Delete relasi proyek-developer" << endl;
    cout << " 7. Find proyek" << endl;
    cout << " 8. Find developer" << endl;
    cout << " 9. Find relasi proyek-developer" << endl;
    cout << "10. Show all proyek" << endl;
    cout << "11. Show all developer" << endl;
    cout << "12. Show developer dari proyek tertentu" << endl;
    cout << "13. Show setiap proyek beserta developernya" << endl;
    cout << "14. Show setiap developer beserta proyeknya" << endl;
    cout << "15. Show proyek yang berelasi dengan developer tertentu" << endl;
    cout << "16. Count relasi setiap proyek" << endl;
    cout << "17. Count relasi developer tertentu" << endl;
    cout << "18. Count developer tanpa relasi" << endl;
    cout << "19. Edit relasi (ganti developer dari proyek)" << endl;
    cout << "20. Isi data contoh" << endl;
    cout << " 0. Keluar" << endl;
}

int main() {
    ListProyek LP;
    ListDeveloper LD;
    createListProyek(LP);
    createListDeveloper(LD);

    int pilih = -1;
    while (pilih != 0) {
        tampilMenu();
        pilih = bacaInt("Pilih menu: ");
        cout << endl;

        if (pilih == 1) {
            InfoProyek x;
            x.kodeProyek = baca("Kode proyek   : ");
            if (findProyek(LP, x.kodeProyek) != NULL) {
                cout << "Kode proyek sudah ada." << endl;
            } else {
                x.namaProyek = baca("Nama proyek   : ");
                x.bahasaUtama = baca("Bahasa utama  : ");
                x.durasiHari = bacaInt("Durasi (hari) : ");
                insertLastProyek(LP, alokasiProyek(x));
                cout << "Proyek ditambahkan." << endl;
            }
        } else if (pilih == 2) {
            InfoDeveloper x;
            x.idDev = baca("ID developer      : ");
            if (findDeveloper(LD, x.idDev) != NULL) {
                cout << "ID developer sudah ada." << endl;
            } else {
                x.namaDev = baca("Nama developer    : ");
                x.spesialisasi = baca("Spesialisasi      : ");
                x.tahunPengalaman = bacaInt("Tahun pengalaman  : ");
                insertLastDeveloper(LD, alokasiDeveloper(x));
                cout << "Developer ditambahkan." << endl;
            }
        } else if (pilih == 3) {
            string kp = baca("Kode proyek : ");
            string id = baca("ID developer: ");
            cout << (insertRelasi(LP, LD, kp, id) ? "Relasi ditambahkan."
                     : "Gagal (data tidak ada / relasi sudah ada).") << endl;
        } else if (pilih == 4) {
            cout << (deleteProyek(LP, baca("Kode proyek : ")) ? "Proyek dihapus."
                     : "Proyek tidak ditemukan.") << endl;
        } else if (pilih == 5) {
            cout << (deleteDeveloper(LD, LP, baca("ID developer: ")) ? "Developer dihapus."
                     : "Developer tidak ditemukan.") << endl;
        } else if (pilih == 6) {
            string kp = baca("Kode proyek : ");
            string id = baca("ID developer: ");
            cout << (deleteRelasi(LP, kp, id) ? "Relasi dihapus."
                     : "Relasi tidak ditemukan.") << endl;
        } else if (pilih == 7) {
            adrProyek P = findProyek(LP, baca("Kode proyek : "));
            if (P != NULL) printProyek(P); else cout << "Tidak ditemukan." << endl;
        } else if (pilih == 8) {
            adrDeveloper D = findDeveloper(LD, baca("ID developer: "));
            if (D != NULL) printDeveloper(D); else cout << "Tidak ditemukan." << endl;
        } else if (pilih == 9) {
            string kp = baca("Kode proyek : ");
            string id = baca("ID developer: ");
            cout << (findRelasi(findProyek(LP, kp), id) != NULL ? "Relasi ADA."
                     : "Relasi TIDAK ada.") << endl;
        } else if (pilih == 10) {
            showAllProyek(LP);
        } else if (pilih == 11) {
            showAllDeveloper(LD);
        } else if (pilih == 12) {
            showDeveloperDariProyek(LP, baca("Kode proyek : "));
        } else if (pilih == 13) {
            showSemuaProyekBesertaDeveloper(LP);
        } else if (pilih == 14) {
            showSemuaDeveloperBesertaProyek(LD, LP);
        } else if (pilih == 15) {
            showProyekDariDeveloper(LD, LP, baca("ID developer: "));
        } else if (pilih == 16) {
            showCountRelasiSetiapProyek(LP);
        } else if (pilih == 17) {
            string id = baca("ID developer: ");
            if (findDeveloper(LD, id) == NULL) {
                cout << "Developer tidak ditemukan." << endl;
            } else {
                cout << "Developer " << id << " punya "
                     << countRelasiDeveloper(LP, id) << " relasi." << endl;
            }
        } else if (pilih == 18) {
            cout << "Developer tanpa relasi: "
                 << countDeveloperTanpaRelasi(LD, LP) << endl;
        } else if (pilih == 19) {
            string kp = baca("Kode proyek        : ");
            string lama = baca("ID developer lama  : ");
            string baru = baca("ID developer baru  : ");
            cout << (editRelasi(LP, LD, kp, lama, baru) ? "Relasi diubah."
                     : "Gagal (data tidak ada / developer baru sudah terhubung).") << endl;
        } else if (pilih == 20) {
            isiDataContoh(LP, LD);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
    }
    cout << "Program selesai." << endl;
    return 0;
}
