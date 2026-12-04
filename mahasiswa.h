#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED
#include <string>

#include <iostream> 

using namespace std;

//deklarasi 
struct ElmMhs;
struct ElmMataKuliah;
struct ElmBST;

typedef struct ElmMataKuliah *adrMatkul;
typedef ElmMhs *adrMhs;
typedef ElmBST *adrBST;

//data mahasiswa
struct infotypeMhs{
    string nim;
    string nama;
    string jurusan;
};

//node mahasiswa
struct ElmMhs{
    infotypeMhs info;
    adrMhs next;
    adrMatkul firstMatkul;
};

//data mata kuliah
struct MataKuliah{
    string nama_mk;
    string kode_mk; 
    string dosen_pengampu;
    string kelas;
    string ruang;
    string jadwal;
    int sks;
};

//node mata kuliah pada MLL
struct ElmMataKuliah{
    MataKuliah info;
    adrMatkul next;
    adrMatkul prev;
};

//list mahasiswa
struct ListMahasiswa {
    adrMhs first;
}; 

//function mahasiswa
void createListMahasiswa(ListMahasiswa &L);
adrMhs alokasiMahasiswa(string nim, string nama, string jurusan);
void insertLastMahasiswa(ListMahasiswa &L, adrMhs P);
void showAllMahasiswa(ListMahasiswa L);
adrMhs searchMahasiswa(ListMahasiswa L, string nim);
bool isEmptyMahasiswa(ListMahasiswa L);
void deleteMahasiswa(ListMahasiswa &L, string nim);

//function matkul 
void showMatkulStatus(const string &jenis, const string &pesan);
bool isEmptyMataKuliah(adrMhs p);
adrMatkul addElmMatakuliah(string nama_mk, string kode_mk, string dosen_pengampu, string kelas, string ruang, string jadwal, int sks);
bool addMatkul(adrMhs p, adrMatkul q);
int countSKS(adrMhs p);
adrMatkul findMatkulByKode(adrMhs p,string kode_mk);
void showMatkul(adrMhs p);
void deleteMatkulByKode(adrMhs p, string kode_mk);
void deleteAllMatkul(adrMhs p);

#endif