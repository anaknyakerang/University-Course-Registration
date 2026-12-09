#include "mahasiswa.h"

// ========================================
// DATA MAHASISWA                   
// ========================================

// Membuat list mahasiswa dalam kondisi kosong
void createListMahasiswa(ListMahasiswa &L){
    L.first = nullptr;
}
//// Mengalokasikan atau membuat elemen mahasiswa baru
adrMhs alokasiMahasiswa(string nim, string nama, string jurusan){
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

//================================
//mata kuliah
//================================

void showMatkulStatus(const string &jenis, const string &pesan){
    const string label = "[" + jenis + "] ";
    const string border(label.length() + pesan.length() + 2, '-');

    cout << "+" << border << "+" << endl;
    cout << "| " << label << pesan << " |" << endl;
    cout << "+" << border << "+" << endl;
}

bool isEmptyMataKuliah(adrMhs p){
    return p == nullptr || p->firstMatkul == nullptr;
}

// Membuat node mata kuliah
adrMatkul addElmMatakuliah(string nama_mk, string kode_mk, string dosen_pengampu, string kelas, string ruang, string jadwal, int sks){
    adrMatkul p = new ElmMataKuliah;
    p->info.nama_mk = nama_mk;
    p->info.kode_mk = kode_mk;
    p->info.dosen_pengampu = dosen_pengampu;
    p->info.kelas = kelas;
    p->info.ruang = ruang;
    p->info.jadwal = jadwal;
    p->info.sks = sks;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

bool isEmptyMahasiswa(ListMahasiswa L){
    return L.first == nullptr;
}

bool addMatkul(adrMhs p, adrMatkul q){
    if (p == nullptr || q == nullptr) {
        return false;
    }
    if (findMatkulByKode(p, q->info.kode_mk) != nullptr) {
        showMatkulStatus("PERINGATAN", "Kode " + q->info.kode_mk
                         + " sudah diambil mahasiswa ini.");
        return false;
    }
    if (q->info.sks <= 0) {
        showMatkulStatus("PERINGATAN", "Jumlah SKS harus lebih dari 0.");
        return false;
    }
    if (countSKS(p) + q->info.sks > 24) {
        showMatkulStatus("PERINGATAN", "Total SKS melebihi batas maksimal 24 SKS.");
        return false;
    }

    q->next = nullptr;
    q->prev = nullptr;
    if (p->firstMatkul == nullptr) {
        p->firstMatkul = q;
    } else {
        adrMatkul last = p->firstMatkul;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = q;
        q->prev = last;
    }
    return true;
}

// Menghitung total SKS mata kuliah yang diambil
int countSKS(adrMhs p){
    int totalSKS = 0;
    if (p == nullptr) {
        return totalSKS;
    }
    adrMatkul temp = p->firstMatkul;
    while(temp != NULL){
        totalSKS += temp->info.sks;
        temp = temp->next;
    }
    return totalSKS;
}

// mencari matakuliah berdasarkan kode matkul
adrMatkul findMatkulByKode(adrMhs p,string kode_mk){
    if (p == nullptr) {
        return nullptr;
    }
    adrMatkul current = p->firstMatkul;
    while (current != nullptr) {
        if (current->info.kode_mk == kode_mk) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void showMatkul(adrMhs p){
    if(p == nullptr){
        showMatkulStatus("ERROR", "Data mahasiswa tidak ditemukan.");
    }else if (p->firstMatkul == nullptr){
        showMatkulStatus("PERINGATAN", "Mahasiswa belum mengambil mata kuliah.");
    }else{
        adrMatkul temp = p->firstMatkul;
        int nomor = 1;

        cout << "\n========== MATA KULIAH YANG DIAMBIL ==========" << endl;
        while(temp != nullptr){
            cout << "\n[" << nomor++ << "] " << temp->info.nama_mk
                 << " (" << temp->info.kode_mk << ")" << endl;
            cout << "    Dosen  : " << temp->info.dosen_pengampu << endl;
            cout << "    Kelas  : " << temp->info.kelas << endl;
            cout << "    Ruang  : " << temp->info.ruang << endl;
            cout << "    Jadwal : " << temp->info.jadwal << endl;
            cout << "    SKS    : " << temp->info.sks << endl;
            
            temp = temp->next;
        }
        cout << "\nTotal SKS: " << countSKS(p) << endl;
        cout << "==============================================" << endl;
    }
}


void deleteMatkulByKode(adrMhs p, string kode_mk){
    if (p == nullptr) {
        showMatkulStatus("ERROR", "Data mahasiswa tidak ditemukan.");
        return;
    }

    adrMatkul target = findMatkulByKode(p, kode_mk);
    if (target == nullptr) {
        showMatkulStatus("PERINGATAN", "Kode " + kode_mk
                         + " tidak ditemukan pada daftar matkul mahasiswa.");
        return;
    }

    if (target->prev != nullptr) {
        target->prev->next = target->next;
    } else {
        p->firstMatkul = target->next;
    }
    if (target->next != nullptr) {
        target->next->prev = target->prev;
    }

    delete target;
    showMatkulStatus("SUKSES", "Matkul dengan kode " + kode_mk
                     + " berhasil dihapus dari mahasiswa.");
}


void deleteAllMatkul(adrMhs p){
    if (p == nullptr) {
        return;
    }
    adrMatkul temp = p->firstMatkul;
    while(temp != nullptr){
        adrMatkul toDelete = temp;
        temp = temp->next;
        delete toDelete;
    }
    p->firstMatkul = nullptr;
}

