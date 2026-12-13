#ifndef MATAKULIAH_H_INCLUDED
#define MATAKULIAH_H_INCLUDED
#include "mahasiswa.h"
#include <string>
#include <iostream>

using namespace std;

// Deklarasi
struct ElmMhs;
typedef ElmMhs *adrMhs;
struct ElmMataKuliah;
typedef ElmMataKuliah *adrMatkul;

// Data mata kuliah
struct MataKuliah {
    string nama_mk;
    string kode_mk;
    string dosen_pengampu;
    string kelas;
    string ruang;
    string jadwal;
    int sks;
};

// Node mata kuliah
struct ElmMataKuliah {
    MataKuliah info;
    adrMatkul next;
    adrMatkul prev;
};

// Function matkul
void showMatkulStatus(const string &jenis, const string &pesan);
bool isEmptyMataKuliah(adrMhs p);
adrMatkul addElmMatakuliah(string nama_mk, string kode_mk,
string dosen_pengampu, string kelas,
string ruang, string jadwal, int sks);
bool addMatkul(adrMhs p, adrMatkul q);
int countSKS(adrMhs p);
adrMatkul findMatkulByKode(adrMhs p, string kode_mk);
void showMatkul(adrMhs p);
void deleteMatkulByKode(adrMhs p, string kode_mk);
void deleteAllMatkul(adrMhs p);

#endif