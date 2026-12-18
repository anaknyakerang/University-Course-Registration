
#include "bst.h"

// Membuat BST kosong
adrBST createBST() {
    /*
    I.S : mendeklarasikan struktur bst.
    F.S : bst berhasil dibuat dalam keadaan kosong dengan nilai root NILL.
    */
    return nullptr;
}

// Membuat node BST
adrBST alokasiBST(MataKuliah data) {
    /*
    I.S : data mata kuliah terdefinisi.
    F.S : node bst baru berhasil dibuat dan diisi dengan data mata kuliah. pointer left dan right 
    diatur menjadi NILL.
    */
    adrBST P = new ElmBST;
    P->info = data;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

// Insert BST
adrBST insertBST(adrBST root, MataKuliah data) {
    /*
    I.S : bst dan mata kuliah telah terdefinisi.
    F.S : data mata kuliah berhasil dimasukkan ke bst berdasarkan urutan kode mata kuliah. 
    jika kode sudah ada, dat tidak dimasukkan kembali.
    */
    if (root == nullptr) {
        root = alokasiBST(data);
    } else if (data.kode_mk < root->info.kode_mk) {
        root->left = insertBST(root->left, data);
    } else if (data.kode_mk > root->info.kode_mk) {
        root->right = insertBST(root->right, data);
    } else {
        cout << "Kode mata kuliah sudah terdaftar." << endl;
    }

    return root;
}

// Search BST
adrBST searchBST(adrBST root, string kode_mk) {
    /*
    I.S : bst dan kode mata kuliah telah terdefinisi. 
    F.S : mengembalikan alamat node jika kode mata kuliah ditemukan. jika tidak ditemukan, akan mengembalikan NILL.
    */
    if (root == nullptr || root->info.kode_mk == kode_mk) {
        return root;
    } else if (kode_mk < root->info.kode_mk) {
        return searchBST(root->left, kode_mk);
    } else {
        return searchBST(root->right, kode_mk);
    }
}

// Mencari node terkecil
adrBST findMinBST(adrBST root) {
    /*
    I.S : bst telah terdefinisi.
    F.S : mengembalikan alamat node dengan kode mata kuliah paling kecil, yaitu node yang berada
    di paling kiri pada bst.
    */
    adrBST P = root;

    while (P != nullptr && P->left != nullptr) {
        P = P->left;
    }

    return P;
}

// Delete BST
adrBST deleteBST(adrBST root, string kode_mk) {
    /*
    I.S : bst dan kode mata kuliah terdefinisi. 
    F.S : node dengan mata kuliah yang sesuai berhasil dihapus dari bst. jika node memiliki 2 child, 
    data node digantikan dengan data terkecil dari subtree kanan agar tetap sesuai aturan bst.
    */
    if (root == nullptr) {
        return root;
    }

    if (kode_mk < root->info.kode_mk) {
        root->left = deleteBST(root->left, kode_mk);
    } else if (kode_mk > root->info.kode_mk) {
        root->right = deleteBST(root->right, kode_mk);
    } else {
        if (root->left == nullptr) {
            adrBST temp = root->right;
            delete root;
            root = temp;
        } else if (root->right == nullptr) {
            adrBST temp = root->left;
            delete root;
            root = temp;
        } else {
            adrBST temp = findMinBST(root->right);
            root->info = temp->info;
            root->right = deleteBST(root->right, temp->info.kode_mk);
        }
    }

    return root;
}

// Traversal Inorder
void inorderBST(adrBST root) {
    /*
    I.S : bst telah terdefinisi.
    F.S : menampilkan seluruh mata kuliah dengan urutan subtree kiri, root, dan subtree kanan.
    */
    if (root != nullptr) {
        inorderBST(root->left);
        cout << root->info.kode_mk << " - "
             << root->info.nama_mk << endl;
        inorderBST(root->right);
    }
}

// Traversal Preorder
void preorderBST(adrBST root) {
    /*
    I.S : bst telah terdefinisi. 
    F.S : menampilkan seluruh data mata kuilah dengan urutan root, subtree kiri, dan subtree kanan.
    */
    if (root != nullptr) {
        cout << root->info.kode_mk << " - "
             << root->info.nama_mk << endl;
        preorderBST(root->left);
        preorderBST(root->right);
    }
}

// Traversal Postorder
void postorderBST(adrBST root) {
    /*
    I.S : bst telah terdefinisi. 
    F.S : menampilkan seluruh data mata kuliah dengan urusan subtree kiri, subtree kanan, dan root. 
    */
    if (root != nullptr) {
        postorderBST(root->left);
        postorderBST(root->right);
        cout << root->info.kode_mk << " - "
             << root->info.nama_mk << endl;
    }
}
