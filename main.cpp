#include "mahasiswa.h"
#include "bst.h"
#include "dummy.cpp"
#include "matkul.h"
#include <iostream>
#include <string>

using namespace std;

int main(){
    ListMahasiswa L;
    createListMahasiswa(L);
    isiDataDummyMahasiswa(L);

    adrBST root = createBST();
    isiDataDummyBST(root);
    inorderBST(root);

    int pilih = -1;
    int subPilih = -1;
    string nim, nama, jurusan;
    string nama_mk, kode_mk, dosen_pengampu;
    string kelas, ruang, jadwal;
    int sks;

    adrMhs p;
    adrMatkul q;
    adrBST hasil;

    while (pilih != 0) {
        printHeader("UNIVERSITY COURSE REGISTRATION SYSTEM");
        cout << "1. Tambah Mahasiswa" << endl;
        cout << "2. Tampilkan Semua Mahasiswa" << endl;
        cout << "3. Cari Mahasiswa" << endl;
        cout << "4. Tambah Mata Kuliah" << endl;
        cout << "5. Hapus Mata Kuliah" << endl;
        cout << "6. Tampilkan KRS Mahasiswa" << endl;
        cout << "7. Hapus Mahasiswa" << endl;
        cout << "8. Fitur Unik" << endl;
        cout << "9. Traversal Preorder" << endl;
        cout << "10. Traversal Inorder" << endl;
        cout << "11. Traversal Postorder" << endl;
        cout << "0. Keluar" << endl;
        printLine('-', 72);
        cout << "Pilih menu [0-11]: ";
        cin >> pilih;
        cout << endl;

        // MENU 1: Tambah Mahasiswa
        if (pilih == 1) {
            printHeader("TAMBAH MAHASISWA");
            cout << "Masukkan NIM: ";
            cin >> nim;
            if (searchMahasiswa(L, nim) == nullptr) {
                cout << "Masukkan Nama: ";
                cin >> nama;
                cout << "Masukkan Jurusan: ";
                cin >> jurusan;
                p = alokasiMahasiswa(nim, nama, jurusan);
                insertLastMahasiswa(L, p);
                showMatkulStatus("OK", "Mahasiswa berhasil ditambahkan.");
            } else {
                showMatkulStatus("WARN", "NIM sudah terdaftar.");
            }
        }
        // MENU 2: Tampilkan Semua Mahasiswa
        else if (pilih == 2) {
            showAllMahasiswa(L);
        }
        // MENU 3: Cari Mahasiswa
        else if (pilih == 3) {
            printHeader("CARI MAHASISWA");
            cout << "Masukkan NIM mahasiswa: ";
            cin >> nim;
            p = searchMahasiswa(L, nim);
            if (p != nullptr) {
                showMatkulStatus("OK", "Mahasiswa ditemukan.");
                cout << "NIM     : " << p->info.nim << endl;
                cout << "Nama    : " << p->info.nama << endl;
                cout << "Jurusan : " << p->info.jurusan << endl;
            } else {
                showMatkulStatus("ERROR", "Mahasiswa tidak ditemukan.");
            }
        }
        // MENU 4: Tambah Mata Kuliah
        else if (pilih == 4) {
            printHeader("TAMBAH MATA KULIAH");
            cout << "Masukkan NIM mahasiswa: ";
            cin >> nim;
            p = searchMahasiswa(L, nim);
            if (p != nullptr) {
                cout << "Masukkan Kode Mata Kuliah: ";
                cin >> kode_mk;
                hasil = searchBST(root, kode_mk);
                if (hasil != nullptr) {
                    q = addElmMatakuliah(
                        hasil->info.nama_mk,
                        hasil->info.kode_mk,
                        hasil->info.dosen_pengampu,
                        hasil->info.kelas,
                        hasil->info.ruang,
                        hasil->info.jadwal,
                        hasil->info.sks
                    );
                    if (addMatkul(p, q)) {
                        showMatkulStatus("OK", "Matkul " + hasil->info.nama_mk
                                         + " berhasil ditambahkan.");
                    } else {
                        delete q;
                    }
                } else {
                    cout << "Masukkan Nama Mata Kuliah: ";
                    cin >> nama_mk;
                    cout << "Masukkan Dosen Pengampu: ";
                    cin >> dosen_pengampu;
                    cout << "Masukkan Kelas: ";
                    cin >> kelas;
                    cout << "Masukkan Ruang: ";
                    cin >> ruang;
                    cout << "Masukkan Jadwal: ";
                    cin >> jadwal;
                    cout << "Masukkan SKS: ";
                    cin >> sks;
                    q = addElmMatakuliah(
                        nama_mk,
                        kode_mk,
                        dosen_pengampu,
                        kelas,
                        ruang,
                        jadwal,
                        sks
                    );
                    if (addMatkul(p, q)) {
                        root = insertBST(root, q->info);
                        showMatkulStatus("OK", "Matkul " + nama_mk
                                         + " berhasil ditambahkan.");
                    } else {
                        delete q;
                    }
                }
            } else {
                showMatkulStatus("ERROR", "Mahasiswa dengan NIM " + nim
                                 + " tidak ditemukan.");
            }
        }
        // MENU 5: Hapus Mata Kuliah
        else if (pilih == 5) {
            printHeader("HAPUS MATA KULIAH");
            cout << "Masukkan NIM mahasiswa: ";
            cin >> nim;
            p = searchMahasiswa(L, nim);
            if (p != nullptr) {
                cout << "Masukkan Kode Mata Kuliah: ";
                cin >> kode_mk;
                deleteMatkulByKode(p, kode_mk);
            } else {
                showMatkulStatus("ERROR", "Mahasiswa dengan NIM " + nim
                                 + " tidak ditemukan.");
            }
        }
        // MENU 6: Tampilkan KRS Mahasiswa
        else if (pilih == 6) {
            printHeader("TAMPILKAN KRS MAHASISWA");
            cout << "Masukkan NIM mahasiswa: ";
            cin >> nim;
            p = searchMahasiswa(L, nim);
            if (p != nullptr) {
                showMatkul(p);
            } else {
                showMatkulStatus("ERROR", "Mahasiswa dengan NIM " + nim
                                 + " tidak ditemukan.");
            }
        }
        // MENU 7: Hapus Mahasiswa
        else if (pilih == 7) {
            printHeader("HAPUS MAHASISWA");
            cout << "Masukkan NIM mahasiswa: ";
            cin >> nim;
            deleteMahasiswa(L, nim);
        }
        // MENU 8: Fitur Unik (sub-menu)
        else if (pilih == 8) {
            subPilih = -1;
            while (subPilih != 0) {
                printHeader("FITUR UNIK KRS");
                cout << "1. Rekap Beban SKS & Kategori Studi" << endl;
                cout << "2. Deteksi Bentuk Jadwal Otomatis" << endl;
                cout << "3. Clone/Salin Daftar MK Antar Mahasiswa" << endl;
                cout << "0. Kembali ke Menu Utama" << endl;
                printLine('-', 72);
                cout << "Pilih menu [0-3]: ";
                cin >> subPilih;
                cout << endl;

                if (subPilih == 1) {
                    printHeader("REKAP BEBAN SKS & KATEGORI STUDI");
                    cout << "Masukkan NIM mahasiswa: ";
                    cin >> nim;
                    p = searchMahasiswa(L, nim);
                    if (p != nullptr) {
                        showMatkul(p);
                    } else {
                        showMatkulStatus("ERROR", "Mahasiswa dengan NIM " + nim
                                         + " tidak ditemukan.");
                    }
                } else if (subPilih == 2) {
                    printHeader("DETEKSI BENTUK JADWAL OTOMATIS");
                    cout << "Masukkan NIM mahasiswa: ";
                    cin >> nim;
                    p = searchMahasiswa(L, nim);
                    if (p != nullptr) {
                        deteksiBentrokJadwal(p);
                    } else {
                        showMatkulStatus("ERROR", "Mahasiswa dengan NIM " + nim
                                         + " tidak ditemukan.");
                        pressEnterToContinue();
                    }
                } else if (subPilih == 3) {
                    printHeader("CLONE/SALIN DAFTAR MK ANTAR MAHASISWA");
                    cout << "Masukkan NIM mahasiswa sumber: ";
                    cin >> nim;
                    adrMhs source = searchMahasiswa(L, nim);
                    if (source != nullptr) {
                        cout << "Masukkan NIM mahasiswa target: ";
                        cin >> nim;
                        adrMhs target = searchMahasiswa(L, nim);
                        if (target != nullptr) {
                            cloneDaftarMatkul(source, target);
                        } else {
                            showMatkulStatus("ERROR", "Mahasiswa target dengan NIM " + nim
                                             + " tidak ditemukan.");
                        }
                    } else {
                        showMatkulStatus("ERROR", "Mahasiswa sumber dengan NIM " + nim
                                         + " tidak ditemukan.");
                    }
                } else if (subPilih == 0) {
                    // kembali ke menu utama
                } else {
                    showMatkulStatus("ERROR", "Pilihan tidak valid.");
                }
                if (subPilih != 0) {
                    pressEnterToContinue();
                }
            }
        }
        // MENU 9: Traversal Preorder
        else if (pilih == 9) {
            printHeader("TRAVERSAL PREORDER");
            if (root == nullptr) {
                showMatkulStatus("WARN", "Belum ada data mata kuliah.");
            } else {
                preorderBST(root);
            }
        }
        // MENU 10: Traversal Inorder
        else if (pilih == 10) {
            printHeader("TRAVERSAL INORDER");
            if (root == nullptr) {
                showMatkulStatus("WARN", "Belum ada data mata kuliah.");
            } else {
                inorderBST(root);
            }
        }
        // MENU 11: Traversal Postorder
        else if (pilih == 11) {
            printHeader("TRAVERSAL POSTORDER");
            if (root == nullptr) {
                showMatkulStatus("WARN", "Belum ada data mata kuliah.");
            } else {
                postorderBST(root);
            }
        }
        // MENU 0: Keluar
        else if (pilih == 0) {

            cout << "Terima kasih telah mencoba!\nSemoga sukses semuanya!\n\n";
            cout << "+-----------------------------------------+" << endl;
            cout << "|              Created By                 |" << endl;
            cout << "| Kayla Sabrina Rayghita                  |" << endl;
            cout << "| NIM : 103012500085                      |" << endl;
            cout << "| Mirza Zulfadhli Amin                    |" << endl;
            cout << "| NIM : 103012500093                      |" << endl;
            cout << "| Mutiara Putri Syifani                   |" << endl;
            cout << "| NIM : 103012530051                      |" << endl;
            cout << "|_________________________________________|" << endl;

        }
        else {
            showMatkulStatus("ERROR", "Pilihan tidak valid.");
        }

        if (pilih != 0) {
            pressEnterToContinue();
        }
    }

    return 0;
}
