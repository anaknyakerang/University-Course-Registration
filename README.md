# University Course Registration

Aplikasi konsol C++ untuk mengelola data mahasiswa dan mata kuliah yang diambil. Proyek ini menggunakan linked list dan binary search tree (BST) sebagai struktur data utama.

## Fitur

- Menambahkan, mencari, menampilkan, dan menghapus data mahasiswa.
- Menambahkan mata kuliah ke daftar mahasiswa, menampilkan daftar tersebut, dan menghapus mata kuliah berdasarkan kode.
- Membatasi total beban mata kuliah setiap mahasiswa hingga 24 SKS.
- Mencegah mahasiswa mengambil mata kuliah dengan kode yang sama lebih dari sekali.
- Menampilkan isi BST katalog mata kuliah dengan traversal preorder, inorder, dan postorder.

## Struktur Proyek

| Berkas                           | Tanggung jawab                                                  |
| -------------------------------- | --------------------------------------------------------------- |
| [`main.cpp`](main.cpp)           | Titik masuk program dan menu interaktif.                        |
| [`mahasiswa.h`](mahasiswa.h)     | Deklarasi struktur data serta fungsi mahasiswa dan mata kuliah. |
| [`mahasiswa.cpp`](mahasiswa.cpp) | Operasi data mahasiswa dan daftar mata kuliah per mahasiswa.    |
| [`bst.h`](bst.h)                 | Deklarasi struktur dan fungsi BST.                              |
| [`bst.cpp`](bst.cpp)             | Operasi katalog mata kuliah berbasis BST dan traversal.         |

## Persyaratan

- Kompiler C++ yang mendukung C++11 atau lebih baru.
- GNU `g++` untuk perintah build di bawah.

Tidak ada pustaka eksternal yang diperlukan.

## Build dan Menjalankan

### Windows (PowerShell dengan MinGW-w64)

Dari direktori proyek, jalankan:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp mahasiswa.cpp bst.cpp -o registrasi.exe
.\registrasi.exe
```

### Linux atau macOS

```sh
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp mahasiswa.cpp bst.cpp -o registrasi
./registrasi
```

Setelah program berjalan, pilih operasi melalui menu yang ditampilkan. Tambahkan data mahasiswa terlebih dahulu sebelum mengelola mata kuliah miliknya.

## Alur Mata Kuliah

Saat kode mata kuliah belum ada di BST, program meminta nama, dosen, kelas, ruang, jadwal, dan jumlah SKS. Jika kode sudah tersimpan, data mata kuliah tersebut digunakan kembali. Mata kuliah baru masuk ke katalog setelah berhasil ditambahkan ke daftar seorang mahasiswa.

Penghapusan mata kuliah dari menu menghapusnya dari daftar mahasiswa yang dipilih, bukan dari katalog BST. Data mahasiswa, katalog, dan pendaftaran hanya disimpan selama program berjalan; semuanya hilang ketika program ditutup.

## Batasan Input

- Nilai dimasukkan melalui terminal dan dibaca sebagai satu kata. Nama atau data lain yang mengandung spasi belum didukung.
- Total SKS untuk setiap mahasiswa tidak boleh melebihi 24.

## Anggota Kelompok

| Nama                   | NIM          |
| ---------------------- | ------------ |
| Kayla Sabrina Rayghita | 103012500085 |
| Mirza Zulfadhli Amin   | 103012500093 |
| Mutiara Putri Syifani  | 103012530051 |

## Informasi Akademik

**Mata Kuliah:** Struktur Data

Proyek ini dikembangkan untuk mengimplementasikan LinkList, Multi List, dan BST

---

_Dikembangkan untuk keperluan akademik._
