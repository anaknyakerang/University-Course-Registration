#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED

#include <string>
#include <iostream>
#include "matkul.h"

using namespace std;

// Deklarasi
struct ElmMhs;

typedef ElmMhs *adrMhs;

// Data mahasiswa
struct infotypeMhs {
    string nim;
    string nama;
    string jurusan;
};

// Node mahasiswa
struct ElmMhs {
    infotypeMhs info;
    adrMhs next;
    adrMatkul firstMatkul;
};

// List mahasiswa
struct ListMahasiswa {
    adrMhs first;
};

/*
 * I.S. : L adalah list mahasiswa yang akan dibuat.
 * F.S. : List L dalam kondisi kosong (first = nullptr).
 */
void createListMahasiswa(ListMahasiswa &L);

/*
 * I.S. : nim, nama, dan jurusan adalah data mahasiswa baru.
 * F.S. : Mengembalikan pointer node mahasiswa baru yang sudah diisi
 *        dan siap disisipkan (next = nullptr, firstMatkul = nullptr).
 */
adrMhs alokasiMahasiswa(string nim, string nama, string jurusan);

/*
 * I.S. : L adalah list mahasiswa, P adalah pointer node mahasiswa baru.
 * F.S. : P disisipkan ke bagian paling akhir list L.
 */
void insertLastMahasiswa(ListMahasiswa &L, adrMhs P);

/*
 * I.S. : L adalah list mahasiswa.
 * F.S. : Menampilkan seluruh data mahasiswa yang tersimpan dalam list L.
 */
void showAllMahasiswa(ListMahasiswa L);

/*
 * I.S. : L adalah list mahasiswa, nim adalah NIM yang dicari.
 * F.S. : Mengembalikan pointer node mahasiswa dengan NIM yang cocok,
 *        atau nullptr jika tidak ditemukan.
 */
adrMhs searchMahasiswa(ListMahasiswa L, string nim);

/*
 * I.S. : L adalah list mahasiswa.
 * F.S. : Mengembalikan true jika list kosong (first = nullptr),
 *        false sebaliknya.
 */
bool isEmptyMahasiswa(ListMahasiswa L);

/*
 * I.S. : L adalah list mahasiswa, nim adalah NIM mahasiswa yang dihapus.
 * F.S. : Seluruh mata kuliah milik mahasiswa tersebut dihapus, lalu
 *        node mahasiswa dihapus dari list dan memori dibebaskan.
 */
void deleteMahasiswa(ListMahasiswa &L, string nim);

#endif
