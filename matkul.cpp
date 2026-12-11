#include "matkul.h"
#include "mahasiswa.h"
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