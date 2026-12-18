#include "mahasiswa.h"
#include "matkul.h"
// ========================================
// DATA MAHASISWA
// ========================================

/*
 * I.S. : L adalah list mahasiswa yang akan dibuat.
 * F.S. : List L dalam kondisi kosong (first = nullptr).
 */
void createListMahasiswa(ListMahasiswa &L){
    L.first = nullptr;
}

/*
 * I.S. : nim, nama, dan jurusan adalah data mahasiswa baru.
 * F.S. : Mengembalikan pointer node mahasiswa baru yang sudah diisi
 *        dan siap disisipkan (next = nullptr, firstMatkul = nullptr).
 */
adrMhs alokasiMahasiswa(string nim, string nama, string jurusan){
    adrMhs P = new ElmMhs;
    P->info.nim = nim;
    P->info.nama = nama;
    P->info.jurusan = jurusan;
    P->next = nullptr;
    P->firstMatkul = nullptr;
    return P;
}

/*
 * I.S. : L adalah list mahasiswa, P adalah pointer node mahasiswa baru.
 * F.S. : P disisipkan ke bagian paling akhir list L.
 */
void insertLastMahasiswa(ListMahasiswa &L, adrMhs P){
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrMhs Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

/*
 * I.S. : L adalah list mahasiswa.
 * F.S. : Menampilkan seluruh data mahasiswa yang tersimpan dalam list L
 *        dalam format tabel sederhana.
 */
void showAllMahasiswa(ListMahasiswa L){
    printHeader("DAFTAR MAHASISWA");
    if (L.first == nullptr) {
        showMatkulStatus("WARN", "Data mahasiswa masih kosong.");
    } else {
        adrMhs P = L.first;
        int no = 1;
        while (P != nullptr) {
            cout << "| " << setw(3) << left << no
                 << setw(14) << left << P->info.nim
                 << setw(28) << left << P->info.nama
                 << setw(20) << left << P->info.jurusan
                 << " |" << endl;
            P = P->next;
            no = no + 1;
        }
        printLine('-', 72);
    }
    pressEnterToContinue();
}

/*
 * I.S. : L adalah list mahasiswa, nim adalah NIM yang dicari.
 * F.S. : Mengembalikan pointer node mahasiswa dengan NIM yang cocok,
 *        atau nullptr jika tidak ditemukan.
 */
adrMhs searchMahasiswa(ListMahasiswa L, string nim){
    adrMhs result = nullptr;
    adrMhs P = L.first;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.nim == nim) {
            result = P;
            found = true;
        } else {
            P = P->next;
        }
    }
    return result;
}

/*
 * I.S. : L adalah list mahasiswa.
 * F.S. : Mengembalikan true jika list kosong (first = nullptr),
 *        false sebaliknya.
 */
bool isEmptyMahasiswa(ListMahasiswa L){
    bool result = (L.first == nullptr);
    return result;
}

/*
 * I.S. : L adalah list mahasiswa, nim adalah NIM mahasiswa yang dihapus.
 * F.S. : Seluruh mata kuliah milik mahasiswa tersebut dihapus, lalu
 *        node mahasiswa dihapus dari list dan memori dibebaskan.
 */
void deleteMahasiswa(ListMahasiswa &L, string nim){
    adrMhs target = searchMahasiswa(L, nim);
    if (target == nullptr) {
        showMatkulStatus("ERROR", "Mahasiswa dengan NIM " + nim + " tidak ditemukan.");
    } else {
        deleteAllMatkul(target);
        if (target == L.first) {
            L.first = target->next;
        } else {
            adrMhs prev = L.first;
            while (prev->next != target) {
                prev = prev->next;
            }
            prev->next = target->next;
        }
        delete target;
        showMatkulStatus("OK", "Data mahasiswa berhasil dihapus.");
    }
    pressEnterToContinue();
}

