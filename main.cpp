
#include "mahasiswa.h"
#include "bst.h"
#include "dummy.cpp"
#include "matkul.h"
#include <iostream>
#include <string>

using namespace std;

int main() {

   ListMahasiswa L;
   createListMahasiswa(L);
   isiDataDummyMahasiswa(L);

   adrBST root = createBST();
   isiDataDummyBST(root);
   inorderBST(root);

    int pilih = -1;
    string nim, nama, jurusan;
    string nama_mk, kode_mk, dosen_pengampu;
    string kelas, ruang, jadwal;
    int sks;

    adrMhs p;
    adrMatkul q;
    adrBST hasil;

    createListMahasiswa(L);
    root = createBST();

    while (pilih != 0) {

        cout << "\n========================================\n";
        cout << "   UNIVERSITY COURSE REGISTRATION SYSTEM\n";
        cout << "========================================\n";
        cout << "1. Tambah Mahasiswa\n";
        cout << "2. Tampilkan Semua Mahasiswa\n";
        cout << "3. Cari Mahasiwa\n";
        cout << "4. Tambah Mata Kuliah\n";
        cout << "5. Hapus Mata Kuliah\n";
        cout << "6. Tampilkan Mata Kuliah Mahasiswa\n";
        cout << "7. Hapus Mahasiswa\n";
        cout << "8. Traversal Preorder\n";
        cout << "9. Traversal Postorder\n";
        cout << "10. Traversal Inorder\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        cout << endl;

        // MENU 1: Tambah Mahasiswa
        if (pilih == 1) {

            cout << "Masukkan NIM: ";
            cin >> nim;

            if (searchMahasiswa(L, nim) == nullptr) {

                cout << "Masukkan Nama: ";
                cin >> nama;

                cout << "Masukkan Jurusan: ";
                cin >> jurusan;

                p = alokasiMahasiswa(nim, nama, jurusan);
                insertLastMahasiswa(L, p);

                cout << "Mahasiswa berhasil ditambahkan." << endl;

            } else {

                cout << "NIM sudah terdaftar." << endl;
            }

        }

        // MENU 2: Tampilkan Semua Mahasiswa
        else if (pilih == 2) {

            cout << "===== DAFTAR MAHASISWA =====" << endl;
            showAllMahasiswa(L);

        }

        // MENU 3: Cari Mahasiswa
        else if (pilih == 3) {

            cout << "Masukkan NIM mahasiswa: ";
            cin >> nim;

            p = searchMahasiswa(L, nim);

            if (p != nullptr) {

                cout << "\nMahasiswa ditemukan!" << endl;
                cout << "NIM     : " << p->info.nim << endl;
                cout << "Nama    : " << p->info.nama << endl;
                cout << "Jurusan : " << p->info.jurusan << endl;

            } else {

                cout << "Mahasiswa tidak ditemukan." << endl;
            }

        }

        // MENU 4: Tambah Mata Kuliah
        else if (pilih == 4) {

            cout << "========== TAMBAH MATA KULIAH ==========" << endl;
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
                        showMatkulStatus("SUKSES", "Matkul " + hasil->info.nama_mk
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

                    MataKuliah data;

                    data.nama_mk = nama_mk;
                    data.kode_mk = kode_mk;
                    data.dosen_pengampu = dosen_pengampu;
                    data.kelas = kelas;
                    data.ruang = ruang;
                    data.jadwal = jadwal;
                    data.sks = sks;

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
                        root = insertBST(root, data);
                        showMatkulStatus("SUKSES", "Matkul " + nama_mk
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

            cout << "========== HAPUS MATA KULIAH ==========" << endl;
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

        // MENU 6: Tampilkan Mata Kuliah Mahasiswa
        else if (pilih == 6) {

            cout << "========== DAFTAR MATA KULIAH ==========" << endl;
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

            cout << "Masukkan NIM mahasiswa: ";
            cin >> nim;

            deleteMahasiswa(L, nim);

        }

        // MENU 8: Traversal Preorder
        else if (pilih == 8) {

            cout << "===== TRAVERSAL PREORDER =====" << endl;

            if (root == nullptr) {
                showMatkulStatus("PERINGATAN", "Belum ada data mata kuliah.");
            } else {
                preorderBST(root);
            }

        }

        // MENU 9: Traversal Postorder
        else if (pilih == 9) {

            cout << "===== TRAVERSAL POSTORDER =====" << endl;

            if (root == nullptr) {
                showMatkulStatus("PERINGATAN", "Belum ada data mata kuliah.");
            } else {
                postorderBST(root);
            }

        }

        // MENU 10: Traversal Inorder
        else if (pilih == 10) {

            cout << "===== TRAVERSAL INORDER =====" << endl;

            if (root == nullptr) {
                showMatkulStatus("PERINGATAN", "Belum ada data mata kuliah.");
            } else {
                inorderBST(root);
            }

        }

        // MENU 0: Keluar
        else if (pilih == 0) {

            cout << "Terima kasih telah mencoba!\nSemoga sukses semuanya!\n\n";
            cout << "+-----------------------------------------+" << endl;
            cout << "|              Created By                 |" << endl;
            cout << "| Kayla Sabrina Rayghita                  |" << endl;
            cout << "| NIM : 103012500085                      |" << endl;
            cout << "| Mirza Zulfadhli Amin                     |" << endl;
            cout << "| NIM : 103012500093                      |" << endl;
            cout << "| Mutiara Putri Syifani                   |" << endl;
            cout << "| NIM : 103012530051                      |" << endl;
            cout << "|_________________________________________|" << endl;

        }

        else {

            cout << "Pilihan tidak valid." << endl;
        }

    }

    return 0;
}
