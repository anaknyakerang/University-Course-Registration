#include "mahasiswa.h"
#include "matkul.h"
// ========================================
// DATA MAHASISWA                   
// ========================================

// Membuat list mahasiswa dalam kondisi kosong
void createListMahasiswa(ListMahasiswa &L){
    /*
    I.S : list mahasiswa L.
    F.S : list mahasiswa L diinisialisasi dalam keadaan bernilai NILL.
    */
    L.first = nullptr;
}
//// Mengalokasikan atau membuat elemen mahasiswa baru
adrMhs alokasiMahasiswa(string nim, string nama, string jurusan){
    /*
    I.S : nim, nama, dan jurusan sebagai parameter.
    F.S : node mahasiswa baru dibuat dan diisi dengan data yang diberikan. pointer next dan firstMatkul menjadi NILL, 
    dan mengembalikan alamat elemen mahasiswa.
    */
    adrMhs P = new ElmMhs;
    P->info.nim = nim;
    P->info.nama = nama;
    P->info.jurusan = jurusan;
    P->next = nullptr;
    P->firstMatkul = nullptr;
    return P;
}

// Mencari mahasiswa berdasarkan NIM
adrMhs searchMahasiswa(ListMahasiswa L, string nim){
    /*
    I.S : diketahui list mahasiswa dan nim yang akan dicari.
    F.S : keluaran berupa alamat mahasiswa jika nim ditemukan, dan jika tidak akan mengembalikan NIL.
    */
    adrMhs P = L.first;
    while (P != NULL) {
        if (P->info.nim == nim) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

// Menambahkan mahasiswa ke bagian paling akhir list
void insertLastMahasiswa(ListMahasiswa &L, adrMhs P){
    /*
    I.S : list mahasiswa dan node mahasiswa tersedia.
    F.S : node mahasiswa berhasil ditambahkan ke akhir list. jika list masih kosong, maka L.first akan menjadi node pertama.
    */
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrMhs Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

// Menampilkan seluruh data mahasiswa yang tersimpan
void showAllMahasiswa(ListMahasiswa L){
    /*
    I.S : list mahasiswa terdefinisi, baik datanya kosong ataupun tidak. 
    F.S : jika data ditemukan akan menampilkan seluruh data, berupa nim, nama, dan jurusan. 
    apabila data kosong, akan menampilkan "Data mahasiswa masih kosong".
    */
    if (L.first == NULL) {
        cout << "Data mahasiswa masih kosong." << endl;
        return;
    }
    adrMhs P = L.first;
    int no = 1;
    while (P != NULL) {
        cout << no++ << ". NIM   : " << P->info.nim << endl;
        cout << "   Nama  : " << P->info.nama << endl;
        cout << "   Jurusan : " << P->info.jurusan << endl;
        cout << "-----------------------------------" << endl;
        P = P->next;
    }
}

// Menghapus mahasiswa berdasarkan NIM
// Sebelum menghapus mahasiswa, seluruh mata kuliahnya dihapus
void deleteMahasiswa(ListMahasiswa &L, string nim){
    /*
    I.S : nim mahasiswa yang akan diketahui telah terdefinisi.
    F.S : jika nim ditemukan, data mahasiswa beserta seluruh amta kuliahnya akan dihapus. 
    jika tidak ditemukan, data akan tetap sama seperti sebelumnya.
    */
    adrMhs target = searchMahasiswa(L, nim);
    if (target == NULL) {
        cout << "Mahasiswa dengan NIM " << nim << " tidak ditemukan." << endl;
        return;
    }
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
    cout << "Data mahasiswa berhasil dihapus." << endl;
}



