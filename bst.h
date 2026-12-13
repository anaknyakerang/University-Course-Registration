
#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "mahasiswa.h"

// Deklarasi pointer BST
struct ElmBST;
typedef ElmBST *adrBST;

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
