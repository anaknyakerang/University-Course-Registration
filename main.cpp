
#include "bst.h"

int main() {
    ListMahasiswa L;
    adrBST root = createBST();

    int pilih = -1;
    string nim, nama, jurusan;
    string kode_mk, nama_mk, dosen_pengampu;
    string kelas, ruang, jadwal;
    int sks;

    createListMahasiswa(L);

    while (pilih != 0) {
        cout << "\n========================================" << endl;
        cout << " UNIVERSITY COURSE REGISTRATION SYSTEM" << endl;
        cout << "========================================" << endl;

        cout << "\n--- MENU MAHASISWA ---" << endl;
        cout << "1. Tambah Mahasiswa" << endl;
        cout << "2. Tampilkan Semua Mahasiswa" << endl;
        cout << "3. Cari Mahasiswa" << endl;
        cout << "4. Hapus Mahasiswa" << endl;

        cout << "\n--- MENU MATA KULIAH ---" << endl;
        cout << "5. Tambah Mata Kuliah ke BST" << endl;
        cout << "6. Cari Mata Kuliah" << endl;
        cout << "7. Tambah Mata Kuliah ke Mahasiswa" << endl;
        cout << "8. Hapus Mata Kuliah dari Mahasiswa" << endl;
        cout << "9. Tampilkan Mata Kuliah Mahasiswa" << endl;
        cout << "10. Hapus Master Mata Kuliah" << endl;

        cout << "\n--- MENU TRAVERSAL BST ---" << endl;
        cout << "11. Inorder" << endl;
        cout << "12. Preorder" << endl;
        cout << "13. Postorder" << endl;

        cout << "\n0. Keluar" << endl;
        cout << "Pilih: ";
        cin >> pilih;

        cout << endl;

        if (pilih == 1) {
            cout << "Masukkan NIM: ";
            cin >> nim;

            if (searchMahasiswa(L, nim) == nullptr) {
                cout << "Masukkan Nama: ";
                cin >> nama;
                cout << "Masukkan Jurusan: ";
                cin >> jurusan;

                adrMhs P = alokasiMahasiswa(nim, nama, jurusan);
                insertLastMahasiswa(L, P);

                cout << "Mahasiswa berhasil ditambahkan." << endl;
            } else {
                cout << "NIM sudah terdaftar." << endl;
            }

        } else if (pilih == 2) {
            showAllMahasiswa(L);

        } else if (pilih == 3) {
            cout << "Masukkan NIM: ";
            cin >> nim;

            adrMhs P = searchMahasiswa(L, nim);

            if (P == nullptr) {
                cout << "Mahasiswa tidak ditemukan." << endl;
            } else {
                cout << "NIM     : " << P->info.nim << endl;
                cout << "Nama    : " << P->info.nama << endl;
                cout << "Jurusan : " << P->info.jurusan << endl;
            }

        } else if (pilih == 4) {
            cout << "Masukkan NIM mahasiswa: ";
            cin >> nim;

            deleteMahasiswa(L, nim);

        } else if (pilih == 5) {
            cout << "Kode Mata Kuliah: ";
            cin >> kode_mk;

            if (searchBST(root, kode_mk) == nullptr) {
                cout << "Nama Mata Kuliah: ";
                cin >> nama_mk;
                cout << "Dosen Pengampu: ";
                cin >> dosen_pengampu;
                cout << "Kelas: ";
                cin >> kelas;
                cout << "Ruang: ";
                cin >> ruang;
                cout << "Jadwal: ";
                cin >> jadwal;
                cout << "SKS: ";
                cin >> sks;

                if (sks > 0) {
                    MataKuliah data;

                    data.kode_mk = kode_mk;
                    data.nama_mk = nama_mk;
                    data.dosen_pengampu = dosen_pengampu;
                    data.kelas = kelas;
                    data.ruang = ruang;
                    data.jadwal = jadwal;
                    data.sks = sks;

                    root = insertBST(root, data);
                    cout << "Mata kuliah berhasil ditambahkan ke BST." << endl;
                } else {
                    cout << "SKS harus lebih dari 0." << endl;
                }
            } else {
                cout << "Kode mata kuliah sudah terdaftar." << endl;
            }

        } else if (pilih == 6) {
            cout << "Masukkan kode mata kuliah: ";
            cin >> kode_mk;

            adrBST P = searchBST(root, kode_mk);

            if (P == nullptr) {
                cout << "Mata kuliah tidak ditemukan." << endl;
            } else {
                cout << "Kode   : " << P->info.kode_mk << endl;
                cout << "Nama   : " << P->info.nama_mk << endl;
                cout << "Dosen  : " << P->info.dosen_pengampu << endl;
                cout << "Kelas  : " << P->info.kelas << endl;
                cout << "Ruang  : " << P->info.ruang << endl;
                cout << "Jadwal : " << P->info.jadwal << endl;
                cout << "SKS    : " << P->info.sks << endl;
            }

        } else if (pilih == 7) {
            cout << "Masukkan NIM mahasiswa: ";
            cin >> nim;

            adrMhs P = searchMahasiswa(L, nim);

            if (P == nullptr) {
                cout << "Mahasiswa tidak ditemukan." << endl;
            } else {
                cout << "Masukkan kode mata kuliah: ";
                cin >> kode_mk;

                adrBST R = searchBST(root, kode_mk);

                if (R == nullptr) {
                    cout << "Mata kuliah belum terdaftar di BST." << endl;
                } else if (findMatkulByKode(P, kode_mk) != nullptr) {
                    cout << "Mahasiswa sudah mengambil mata kuliah ini." << endl;
                } else if (countSKS(P, root) + R->info.sks > 24) {
                    cout << "Total SKS melebihi batas maksimal 24 SKS." << endl;
                } else {
                    adrMatkul Q = alokasiRelasi(kode_mk);
                    addMatkul(P, Q);
                }
            }

        } else if (pilih == 8) {
            cout << "Masukkan NIM mahasiswa: ";
            cin >> nim;

            adrMhs P = searchMahasiswa(L, nim);

            if (P == nullptr) {
                cout << "Mahasiswa tidak ditemukan." << endl;
            } else {
                cout << "Masukkan kode mata kuliah: ";
                cin >> kode_mk;

                deleteMatkulByKode(P, kode_mk);
            }

        } else if (pilih == 9) {
            cout << "Masukkan NIM mahasiswa: ";
            cin >> nim;

            adrMhs P = searchMahasiswa(L, nim);
            showMatkul(P, root);

        } else if (pilih == 10) {
            cout << "Masukkan kode mata kuliah: ";
            cin >> kode_mk;

            bool sedangDiambil = false;
            adrMhs P = L.first;

            while (P != nullptr) {
                if (findMatkulByKode(P, kode_mk) != nullptr) {
                    sedangDiambil = true;
                }

                P = P->next;
            }

            if (searchBST(root, kode_mk) == nullptr) {
                cout << "Mata kuliah tidak ditemukan." << endl;
            } else if (sedangDiambil) {
                cout << "Mata kuliah masih diambil mahasiswa." << endl;
                cout << "Hapus relasi mahasiswa terlebih dahulu." << endl;
            } else {
                root = deleteBST(root, kode_mk);
                cout << "Master mata kuliah berhasil dihapus." << endl;
            }

        } else if (pilih == 11) {
            if (root == nullptr) {
                cout << "BST masih kosong." << endl;
            } else {
                cout << "Traversal Inorder:" << endl;
                inorderBST(root);
            }

        } else if (pilih == 12) {
            if (root == nullptr) {
                cout << "BST masih kosong." << endl;
            } else {
                cout << "Traversal Preorder:" << endl;
                preorderBST(root);
            }

        } else if (pilih == 13) {
            if (root == nullptr) {
                cout << "BST masih kosong." << endl;
            } else {
                cout << "Traversal Postorder:" << endl;
                postorderBST(root);
            }

        } else if (pilih == 0) {
            cout << "Terima kasih telah mencoba!" << endl;
            cout << "Semoga sukses semuanya!" << endl;

        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    return 0;
}
