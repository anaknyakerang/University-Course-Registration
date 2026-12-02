#include "mahasiswa.h"
#include "bst.h"
#include <string>
#include <iostream>
using namespace std;

int main(){
    ListMahasiswa L; 
    adrBST root; 

    int pilih = -1;
    string nim, nama, jurusan;
    string nama_mk, kode_mk, dosen_pengampu; 
    string kelas, ruang, jadwal;
    int sks; 

    bool berhenti = false;

    adrMhs p;
    adrMatkul q;
    adrBST hasil; 

    createListMahasiswa(L); 
    root = createBST();
    
    while (pilih != 0 && !berhenti){
        cout << "\n========================================\n";
        cout << "   UNIVERSITY COURSE REGISTARATION SYSTEM\n";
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

        if (pilih == 1){
            cout << "Masukkan NIM: ";
            cin >> nim;

            if (searchMahasiswa(L, nim) == nullptr){
                cout << "Masukkan Nama: ";
                cin >> nama; 

                cout << "Masukkan Jurusan: ";
                cin >> jurusan;

                p = alokasiMahasiswa(nim, nama, jurusan);

                insertLastMahasiswa(L, p);
                root = insertBST(root, p->info);

                cout << "Mahasiswa berhasil ditambahkan." << endl;
            } else {
                cout << "NIM sudah terdaftar." << endl;
            }
        }else if (pilih == 2){
            cout << "===== DAFTAR MAHASISWA =====" << endl;
            showAllMahasiswa(L);

        }else if (pilih == 3){
            cout << "Masukkan NIM mahasiswa yang dicari: ";
            cin >> nim;

            hasil = searchBST(root, nim);

            if (hasil != nullptr){
                cout << "Mahasiswa ditemukan." << endl;
                cout << "NIM     : " << hasil->info.nim << endl;
                cout << "Nama    : " << hasil->info.nama << endl;
                cout << "Jurusan : " << hasil->info.jurusan << endl;
            } else {
                cout << "Mahsiswa tidak ditemukan." << endl;
            }
        } else if (pilih == 4){
            cout << "Masukkan NIM mahasiswa: ";
            cin >> nim; 

            p = searchMahasiswa(L, nim);

            if (p != nullptr){
                cout << "Mata Kuliah: ";
                cin >> nama_mk;

                cout << "Kode Mata Kuliah: ";
                cin >> kode_mk;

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

                q = addElmMatakuliah(nama_mk, kode_mk, dosen_pengampu, kelas, ruang, jadwal, sks);

                addMatkul(p, q);
            } else {
                cout << "Mahasiswa tidak ditemukan." << endl;
            }
        } else if (pilih == 5){
            cout << "Masukkan NIM mahasiswa: ";
            cin >> nim; 

            p = searchMahasiswa(L, nim);

            if (p != nullptr){
                cout << "Masukkan kode mata kuliah yang dicari: ";
                cin >> kode_mk;

                deleteMatkulByKode(p, kode_mk);
            } else {
                cout << "Mahasiswa tidak ditemukan." << endl;
            }
        } else if (pilih == 6){
            cout << "Masukkan NIM mahasiswa: ";
            cin >> nim; 

            p = searchMahasiswa(L, nim);

            // lanjutkan

        } else if (pilih == 7){

        } else if (pilih == 8){

        } else if (pilih == 9){

        } else if (pilih == 10){

        } else 
        
    }

    return 0;
}

/*
            cout << "Terima kasih telah mencoba!\nSemoga sukses semuanya!\n\n";
            cout << "+-----------------------------------------+" << endl;
            cout << "|              Created By                 |" << endl;
            cout << "|-----------------------------------------|" << endl;
            cout << "| Kayla Sabrina Rayghita                  |" << endl;
            cout << "| NIM : 103012500085                      |" << endl;
            cout << "|                                         |" << endl;
            cout << "| Mirza Zulfadhli Amin                    |" << endl;
            cout << "| NIM : 103012500093                      |" << endl;
            cout << "|                                         |" << endl;
            cout << "| Mutiara Putri Syifani                   |" << endl;
            cout << "| NIM : 103012530051                      |" << endl;
            cout << "|_________________________________________|" << endl;
*/