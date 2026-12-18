#include "matkul.h"
#include "mahasiswa.h"
//================================
//mata kuliah
//================================

/*
 * I.S. : jenis dan pesan sembarang.
 * F.S. : Tampilkan pesan status ke layar dengan prefix [OK]/[WARN]/[ERROR]/[INFO]
 *        sesuai jenis, tanpa dekorasi berlebihan.
 */
void showMatkulStatus(const string &jenis, const string &pesan){
    string prefix = "[INFO]";
    if (jenis == "SUKSES" || jenis == "OK") {
        prefix = "[OK]";
    } else if (jenis == "PERINGATAN" || jenis == "WARN") {
        prefix = "[WARN]";
    } else if (jenis == "ERROR") {
        prefix = "[ERROR]";
    } else if (jenis == "INFO") {
        prefix = "[INFO]";
    }
    cout << prefix << " " << pesan << endl;
}

/*
 * I.S. : p adalah pointer ke mahasiswa (bisa nullptr).
 * F.S. : Mengembalikan true jika p nullptr atau daftar matkulnya kosong,
 *        false sebaliknya.
 */
bool isEmptyMataKuliah(adrMhs p){
    bool result = (p == nullptr || p->firstMatkul == nullptr);
    return result;
}

/*
 * I.S. : Data mata kuliah lengkap diterima sebagai parameter.
 * F.S. : Mengembalikan pointer node matkul baru yang sudah diisi dan
 *        siap disisipkan (next/prev = nullptr).
 */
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

/*
 * I.S. : p pointer ke mahasiswa, q pointer node matkul yang akan ditambahkan.
 * F.S. : Mengembalikan true jika berhasil ditambahkan (tidak duplikat,
 *        SKS > 0, total tidak melebihi 24), false sebaliknya. List matkul
 *        p diperbarui jika berhasil.
 */
bool addMatkul(adrMhs p, adrMatkul q){
    bool result = false;
    if (p != nullptr && q != nullptr) {
        if (findMatkulByKode(p, q->info.kode_mk) == nullptr) {
            if (q->info.sks > 0) {
                if (countSKS(p) + q->info.sks <= 24) {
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
                    result = true;
                } else {
                    showMatkulStatus("WARN", "Total SKS melebihi batas maksimal 24 SKS.");
                }
            } else {
                showMatkulStatus("WARN", "Jumlah SKS harus lebih dari 0.");
            }
        } else {
            showMatkulStatus("WARN", "Kode " + q->info.kode_mk
                             + " sudah diambil mahasiswa ini.");
        }
    }
    return result;
}

/*
 * I.S. : p pointer ke mahasiswa (bisa nullptr).
 * F.S. : Mengembalikan total SKS semua mata kuliah yang diambil p.
 */
int countSKS(adrMhs p){
    int totalSKS = 0;
    if (p != nullptr) {
        adrMatkul temp = p->firstMatkul;
        while (temp != nullptr) {
            totalSKS += temp->info.sks;
            temp = temp->next;
        }
    }
    return totalSKS;
}

/*
 * I.S. : p pointer ke mahasiswa, kode_mk adalah kode yang dicari.
 * F.S. : Mengembalikan pointer node matkul yang cocok atau nullptr jika
 *        tidak ditemukan / p nullptr.
 */
adrMatkul findMatkulByKode(adrMhs p, string kode_mk){
    adrMatkul result = nullptr;
    if (p != nullptr) {
        adrMatkul current = p->firstMatkul;
        bool found = false;
        while (current != nullptr && !found) {
            if (current->info.kode_mk == kode_mk) {
                result = current;
                found = true;
            } else {
                current = current->next;
            }
        }
    }
    return result;
}

/*
 * I.S. : p pointer ke mahasiswa.
 * F.S. : Menampilkan daftar mata kuliah p dalam tabel terstruktur beserta
 *        footer rekap beban studi, atau pesan jika kosong/tidak ditemukan.
 */
void showMatkul(adrMhs p){
    if (p == nullptr) {
        showMatkulStatus("ERROR", "Data mahasiswa tidak ditemukan.");
    } else if (p->firstMatkul == nullptr) {
        showMatkulStatus("WARN", "Mahasiswa belum mengambil mata kuliah.");
    } else {
        printHeader("KARTU RENCANA STUDI (KRS)");
        cout << "NIM    : " << p->info.nim << endl;
        cout << "Nama   : " << p->info.nama << endl;
        printTableHeader();
        adrMatkul temp = p->firstMatkul;
        int nomor = 1;
        while (temp != nullptr) {
            printTableRow(nomor, temp->info);
            nomor = nomor + 1;
            temp = temp->next;
        }
        int totalSKS = countSKS(p);
        int sisaSKS = 24 - totalSKS;
        string kategori = kategoriBebanStudi(totalSKS);
        printTableFooter(nomor - 1, totalSKS, sisaSKS, kategori);
    }
}

/*
 * I.S. : p pointer ke mahasiswa, kode_mk adalah kode yang akan dihapus.
 * F.S. : Jika ditemukan, node matkul dengan kode_mk dihapus dari daftar p
 *        dan memori dibebaskan; jika tidak, tampilkan peringatan.
 */
void deleteMatkulByKode(adrMhs p, string kode_mk){
    if (p == nullptr) {
        showMatkulStatus("ERROR", "Data mahasiswa tidak ditemukan.");
    } else {
        adrMatkul target = findMatkulByKode(p, kode_mk);
        if (target == nullptr) {
            showMatkulStatus("WARN", "Kode " + kode_mk
                             + " tidak ditemukan pada daftar matkul mahasiswa.");
        } else {
            if (target->prev != nullptr) {
                target->prev->next = target->next;
            } else {
                p->firstMatkul = target->next;
            }
            if (target->next != nullptr) {
                target->next->prev = target->prev;
            }
            delete target;
            showMatkulStatus("OK", "Matkul dengan kode " + kode_mk
                             + " berhasil dihapus dari mahasiswa.");
        }
    }
}

/*
 * I.S. : p pointer ke mahasiswa.
 * F.S. : Seluruh node matkul p dihapus dan memori dibebaskan,
 *        firstMatkul diatur nullptr.
 */
void deleteAllMatkul(adrMhs p){
    if (p != nullptr) {
        adrMatkul temp = p->firstMatkul;
        while (temp != nullptr) {
            adrMatkul toDelete = temp;
            temp = temp->next;
            delete toDelete;
        }
        p->firstMatkul = nullptr;
    }
}

/*
 * I.S. : totalSKS adalah total SKS mata kuliah yang diambil.
 * F.S. : Mengembalikan kategori beban studi: "Ringan" (<12 SKS), "Normal"
 *        (12-23 SKS), atau "Maksimal" (24 SKS).
 */
string kategoriBebanStudi(int totalSKS){
    string kategori;
    if (totalSKS < 12) {
        kategori = "Ringan";
    } else if (totalSKS == 24) {
        kategori = "Maksimal";
    } else {
        kategori = "Normal";
    }
    return kategori;
}

/*
 * I.S. : jadwal adalah string dalam format "Hari JJ:MM-JJ:MM".
 * F.S. : info diisi dengan hari, mulaiMenit, dan selesaiMenit yang
 *        terurai dari jadwal.
 */
void parseJadwal(const string &jadwal, JadwalInfo &info){
    info.hari = "";
    info.mulaiMenit = 0;
    info.selesaiMenit = 0;
    size_t sp = jadwal.find(' ');
    if (sp != string::npos) {
        info.hari = jadwal.substr(0, sp);
        string waktu = jadwal.substr(sp + 1);
        size_t dash = waktu.find('-');
        if (dash != string::npos) {
            string awal = waktu.substr(0, dash);
            string akhir = waktu.substr(dash + 1);
            size_t colon1 = awal.find(':');
            size_t colon2 = akhir.find(':');
            if (colon1 != string::npos && colon2 != string::npos) {
                int j1 = stoi(awal.substr(0, colon1));
                int m1 = stoi(awal.substr(colon1 + 1));
                int j2 = stoi(akhir.substr(0, colon2));
                int m2 = stoi(akhir.substr(colon2 + 1));
                info.mulaiMenit = j1 * 60 + m1;
                info.selesaiMenit = j2 * 60 + m2;
            }
        }
    }
}

/*
 * I.S. : p pointer ke mahasiswa yang sudah mengambil beberapa mata kuliah.
 * F.S. : Menampilkan daftar pasangan mata kuliah yang bentrok jadwalnya
 *        (hari sama dan rentang waktu irisan), atau pesan jika tidak ada.
 */
void deteksiBentrokJadwal(adrMhs p){
    printHeader("DETEKSI BENTUK JADWAL OTOMATIS");
    if (p == nullptr) {
        showMatkulStatus("ERROR", "Data mahasiswa tidak ditemukan.");
    } else if (p->firstMatkul == nullptr || p->firstMatkul->next == nullptr) {
        showMatkulStatus("INFO", "Tidak cukup mata kuliah untuk deteksi bentrok.");
    } else {
        adrMatkul a = p->firstMatkul;
        bool adaBentrok = false;
        while (a != nullptr) {
            adrMatkul b = a->next;
            while (b != nullptr) {
                JadwalInfo ja;
                JadwalInfo jb;
                parseJadwal(a->info.jadwal, ja);
                parseJadwal(b->info.jadwal, jb);
                if (ja.hari == jb.hari) {
                    int mulai = (ja.mulaiMenit > jb.mulaiMenit) ? ja.mulaiMenit : jb.mulaiMenit;
                    int selesai = (ja.selesaiMenit < jb.selesaiMenit) ? ja.selesaiMenit : jb.selesaiMenit;
                    if (mulai < selesai) {
                        if (!adaBentrok) {
                            cout << "Pasangan mata kuliah yang bentrok jadwal:" << endl;
                            adaBentrok = true;
                        }
                        cout << "  - " << a->info.kode_mk << " (" << a->info.nama_mk << ")"
                             << "  vs  " << b->info.kode_mk << " (" << b->info.nama_mk << ")"
                             << " [" << ja.hari << "]" << endl;
                    }
                }
                b = b->next;
            }
            a = a->next;
        }
        if (!adaBentrok) {
            showMatkulStatus("OK", "Tidak ada bentrok jadwal pada mata kuliah yang diambil.");
        }
    }
    pressEnterToContinue();
}

/*
 * I.S. : source dan target adalah pointer ke mahasiswa (target boleh sama
 *        atau berbeda dari source).
 * F.S. : Mengembalikan true jika semua matkul source berhasil disalin ke
 *        target (menghormati batas 24 SKS dan tanpa duplikasi), false jika
 *        ada yang gagal. Daftar matkul target diperbarui.
 */
bool cloneDaftarMatkul(adrMhs source, adrMhs target){
    bool result = false;
    if (source != nullptr && target != nullptr) {
        int total = 0;
        adrMatkul countTemp = source->firstMatkul;
        while (countTemp != nullptr) {
            total = total + 1;
            countTemp = countTemp->next;
        }
        int berhasil = 0;
        adrMatkul curr = source->firstMatkul;
        while (curr != nullptr) {
            if (findMatkulByKode(target, curr->info.kode_mk) == nullptr) {
                adrMatkul salin = addElmMatakuliah(
                    curr->info.nama_mk, curr->info.kode_mk,
                    curr->info.dosen_pengampu, curr->info.kelas,
                    curr->info.ruang, curr->info.jadwal, curr->info.sks);
                if (addMatkul(target, salin)) {
                    berhasil = berhasil + 1;
                } else {
                    delete salin;
                }
            }
            curr = curr->next;
        }
        result = (total > 0 && berhasil == total);
        if (berhasil == total && total > 0) {
            showMatkulStatus("OK", "Clone daftar matkul berhasil disalin ke mahasiswa target.");
        } else if (berhasil > 0) {
            showMatkulStatus("WARN", "Clone sebagian berhasil.");
        } else {
            showMatkulStatus("WARN", "Clone gagal: semua matkul sudah ada pada target.");
        }
    }
    return result;
}

/*
 * I.S. : c adalah karakter garis, len adalah panjang garis.
 * F.S. : Menampilkan garis horizontal sepanjang len dengan karakter c.
 */
void printLine(char c, int len){
    int i = 0;
    while (i < len) {
        cout << c;
        i = i + 1;
    }
    cout << endl;
}

/*
 * I.S. : judul adalah judul section yang akan ditampilkan.
 * F.S. : Menampilkan header section dengan box drawing dan judul di tengah.
 */
void printHeader(const string &judul){
    printLine('=', 72);
    cout << "| " << setw(68) << left << judul << " |" << endl;
    printLine('=', 72);
}

/*
 * I.S. : - (tidak ada parameter)
 * F.S. : Menampilkan header tabel mata kuliah (nama kolom).
 */
void printTableHeader(){
    printLine('-', 72);
    cout << "| " << setw(3) << left << "No"
         << setw(9) << left << "Kode MK"
         << setw(24) << left << "Nama Mata Kuliah"
         << setw(4) << left << "SKS"
         << setw(9) << left << "Kelas"
         << setw(19) << left << "Hari/Jadwal"
         << " |" << endl;
    printLine('-', 72);
}

/*
 * I.S. : no adalah nomor urut, mk adalah data mata kuliah satu baris.
 * F.S. : Menampilkan satu baris data mata kuliah dalam tabel dengan
 *        alignment kolom yang rapi.
 */
void printTableRow(int no, const MataKuliah &mk){
    cout << "| " << setw(3) << left << no
         << setw(9) << left << mk.kode_mk
         << setw(24) << left << mk.nama_mk
         << setw(4) << left << mk.sks
         << setw(9) << left << mk.kelas
         << setw(19) << left << mk.jadwal
         << " |" << endl;
}

/*
 * I.S. : totalMK jumlah mata kuliah, totalSKS total SKS, sisaSKS sisa
 *        kuota, kategori kategori beban studi.
 * F.S. : Menampilkan footer tabel berisi rekap total MK, total SKS/24,
 *        sisa kuota, dan kategori beban studi.
 */
void printTableFooter(int totalMK, int totalSKS, int sisaSKS, const string &kategori){
    printLine('=', 72);
    cout << "| " << left << setw(10) << "Total MK:" << setw(3) << left << totalMK
         << " | " << left << setw(9) << "SKS:" << setw(2) << left << totalSKS << "/24"
         << " | " << left << setw(9) << "Sisa:" << setw(3) << left << sisaSKS
         << " | " << left << setw(9) << "Kat:" << setw(8) << left << kategori
         << " |" << endl;
    printLine('=', 72);
}

/*
 * I.S. : - (tidak ada parameter)
 * F.S. : Menampilkan prompt dan menunggu pengguna menekan Enter sebelum
 *        kembali ke menu sebelumnya.
 */
void pressEnterToContinue(){
    cout << "\nTekan Enter untuk melanjutkan...";
    cin.ignore(10000, '\n');
    cin.get();
}

