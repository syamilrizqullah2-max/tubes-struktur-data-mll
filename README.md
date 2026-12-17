# Sistem Pendataan Proyek Perangkat Lunak & Developer

Tugas Besar Struktur Data (S1 Teknologi Informasi) - Multi Linked List **Tipe A**, bahasa C++.

- **Parent:** Proyek (Single Linked List)
- **Child:** Developer (Single Linked List)
- **Relasi:** M ke N, berupa sub-list relasi yang menempel di tiap proyek (`firstRelasi`)

## Struktur file

| File | Isi | PIC |
|---|---|---|
| `mll.h` | Struct (ADT) dan prototype | Bersama |
| `proyek.cpp` | List Proyek dan fungsi relasi | Syamil Rizqullah Candraputra |
| `developer.cpp` | List Developer, perhitungan, edit relasi | Muhamad Bintang Wiradhika |
| `main.cpp` | Menu utama | Muhamad Bintang Wiradhika |

## Cara kompilasi dan menjalankan

```
g++ -std=c++11 main.cpp proyek.cpp developer.cpp -o tubes
./tubes
```

## Status

**Final (kode 100%)**: seluruh 19 spesifikasi sudah jalan (100 poin).

