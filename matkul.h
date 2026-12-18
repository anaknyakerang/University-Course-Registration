#ifndef MATAKULIAH_H_INCLUDED
#define MATAKULIAH_H_INCLUDED
#include "mahasiswa.h"
#include <string>
#include <iostream>
#include <iomanip>

using namespace std;

// Deklarasi
struct ElmMhs;
typedef ElmMhs *adrMhs;

typedef ElmMataKuliah *adrMatkul;
typedef ElmMhs *adrMhs;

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

// Informasi jadwal yang telah diurai (hari dan rentang waktu dalam menit)
struct JadwalInfo {
    string hari;
    int mulaiMenit;
    int selesaiMenit;
};

// Node mata kuliah
struct ElmMataKuliah {
    MataKuliah info;
    adrMatkul next;
    adrMatkul prev;
};

/*
 * I.S. : jenis dan pesan sembarang.
 * F.S. : Tampilkan pesan status ke layar dengan prefix [OK]/[WARN]/[ERROR]/[INFO]
 *        sesuai jenis, tanpa dekorasi berlebihan.
 */
void showMatkulStatus(const string &jenis, const string &pesan);

/*
 * I.S. : p adalah pointer ke mahasiswa (bisa nullptr).
 * F.S. : Mengembalikan true jika p nullptr atau daftar matkulnya kosong,
 *        false sebaliknya.
 */
bool isEmptyMataKuliah(adrMhs p);

/*
 * I.S. : Data mata kuliah lengkap diterima sebagai parameter.
 * F.S. : Mengembalikan pointer node matkul baru yang sudah diisi dan
 *        siap disisipkan (next/prev = nullptr).
 */
adrMatkul addElmMatakuliah(string nama_mk, string kode_mk,
string dosen_pengampu, string kelas,
string ruang, string jadwal, int sks);

/*
 * I.S. : p pointer ke mahasiswa, q pointer node matkul yang akan ditambahkan.
 * F.S. : Mengembalikan true jika berhasil ditambahkan (tidak duplikat,
 *        SKS > 0, total tidak melebihi 24), false sebaliknya. List matkul
 *        p diperbarui jika berhasil.
 */
bool addMatkul(adrMhs p, adrMatkul q);

/*
 * I.S. : p pointer ke mahasiswa (bisa nullptr).
 * F.S. : Mengembalikan total SKS semua mata kuliah yang diambil p.
 */
int countSKS(adrMhs p);

/*
 * I.S. : p pointer ke mahasiswa, kode_mk adalah kode yang dicari.
 * F.S. : Mengembalikan pointer node matkul yang cocok atau nullptr jika
 *        tidak ditemukan / p nullptr.
 */
adrMatkul findMatkulByKode(adrMhs p, string kode_mk);

/*
 * I.S. : p pointer ke mahasiswa.
 * F.S. : Menampilkan daftar mata kuliah p dalam tabel terstruktur beserta
 *        footer rekap beban studi, atau pesan jika kosong/tidak ditemukan.
 */
void showMatkul(adrMhs p);

/*
 * I.S. : p pointer ke mahasiswa, kode_mk adalah kode yang akan dihapus.
 * F.S. : Jika ditemukan, node matkul dengan kode_mk dihapus dari daftar p
 *        dan memori dibebaskan; jika tidak, tampilkan peringatan.
 */
void deleteMatkulByKode(adrMhs p, string kode_mk);

/*
 * I.S. : p pointer ke mahasiswa.
 * F.S. : Seluruh node matkul p dihapus dan memori dibebaskan,
 *        firstMatkul diatur nullptr.
 */
void deleteAllMatkul(adrMhs p);

/*
 * I.S. : totalSKS adalah total SKS mata kuliah yang diambil.
 * F.S. : Mengembalikan kategori beban studi: "Ringan" (<12 SKS), "Normal"
 *        (12-23 SKS), atau "Maksimal" (24 SKS).
 */
string kategoriBebanStudi(int totalSKS);

/*
 * I.S. : jadwal adalah string dalam format "Hari JJ:MM-JJ:MM".
 * F.S. : info diisi dengan hari, mulaiMenit, dan selesaiMenit yang
 *        terurai dari jadwal.
 */
void parseJadwal(const string &jadwal, JadwalInfo &info);

/*
 * I.S. : p pointer ke mahasiswa yang sudah mengambil beberapa mata kuliah.
 * F.S. : Menampilkan daftar pasangan mata kuliah yang bentrok jadwalnya
 *        (hari sama dan rentang waktu irisan), atau pesan jika tidak ada.
 */
void deteksiBentrokJadwal(adrMhs p);

/*
 * I.S. : source dan target adalah pointer ke mahasiswa (target boleh sama
 *        atau berbeda dari source).
 * F.S. : Mengembalikan true jika semua matkul source berhasil disalin ke
 *        target (menghormati batas 24 SKS dan tanpa duplikasi), false jika
 *        ada yang gagal. Daftar matkul target diperbarui.
 */
bool cloneDaftarMatkul(adrMhs source, adrMhs target);

/*
 * I.S. : c adalah karakter garis, len adalah panjang garis.
 * F.S. : Menampilkan garis horizontal sepanjang len dengan karakter c.
 */
void printLine(char c = '-', int len = 72);

/*
 * I.S. : judul adalah judul section yang akan ditampilkan.
 * F.S. : Menampilkan header section dengan box drawing dan judul di tengah.
 */
void printHeader(const string &judul);

/*
 * I.S. : - (tidak ada parameter)
 * F.S. : Menampilkan header tabel mata kuliah (nama kolom).
 */
void printTableHeader();

/*
 * I.S. : no adalah nomor urut, mk adalah data mata kuliah satu baris.
 * F.S. : Menampilkan satu baris data mata kuliah dalam tabel dengan
 *        alignment kolom yang rapi.
 */
void printTableRow(int no, const MataKuliah &mk);

/*
 * I.S. : totalMK jumlah mata kuliah, totalSKS total SKS, sisaSKS sisa
 *        kuota, kategori kategori beban studi.
 * F.S. : Menampilkan footer tabel berisi rekap total MK, total SKS/24,
 *        sisa kuota, dan kategori beban studi.
 */
void printTableFooter(int totalMK, int totalSKS, int sisaSKS, const string &kategori);

/*
 * I.S. : - (tidak ada parameter)
 * F.S. : Menampilkan prompt dan menunggu pengguna menekan Enter sebelum
 *        kembali ke menu sebelumnya.
 */
void pressEnterToContinue();

#endif
