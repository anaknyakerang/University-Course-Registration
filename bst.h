
#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "mahasiswa.h"

// Data mata kuliah
struct MataKuliah {
    string nama_mk;
    string kode_mk;
    string dosen_pengampu;
    string kelas;
    string ruang;
    string jadwal;
    int sks;
};

// Node BST
struct ElmBST {
    MataKuliah info;
    adrBST left;
    adrBST right;
};

// Fungsi BST
adrBST createBST();
adrBST alokasiBST(MataKuliah data);
adrBST insertBST(adrBST root, MataKuliah data);
adrBST searchBST(adrBST root, string kode_mk);
adrBST findMinBST(adrBST root);
adrBST deleteBST(adrBST root, string kode_mk);

// Traversal
void inorderBST(adrBST root);
void preorderBST(adrBST root);
void postorderBST(adrBST root);

#endif