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

// Function mahasiswa
void createListMahasiswa(ListMahasiswa &L);
adrMhs alokasiMahasiswa(string nim, string nama, string jurusan);
void insertLastMahasiswa(ListMahasiswa &L, adrMhs P);
void showAllMahasiswa(ListMahasiswa L);
adrMhs searchMahasiswa(ListMahasiswa L, string nim);
bool isEmptyMahasiswa(ListMahasiswa L);
void deleteMahasiswa(ListMahasiswa &L, string nim);

#endif