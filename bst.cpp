
#include "bst.h"

// Membuat BST kosong
adrBST createBST() {
    return nullptr;
}

// Membuat node BST
adrBST alokasiBST(MataKuliah data) {
    adrBST P = new ElmBST;
    P->info = data;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

// Insert BST
adrBST insertBST(adrBST root, MataKuliah data) {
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
    adrBST P = root;

    while (P != nullptr && P->left != nullptr) {
        P = P->left;
    }

    return P;
}

// Delete BST
adrBST deleteBST(adrBST root, string kode_mk) {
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
    if (root != nullptr) {
        inorderBST(root->left);
        cout << root->info.kode_mk << " - "
             << root->info.nama_mk << endl;
        inorderBST(root->right);
    }
}

// Traversal Preorder
void preorderBST(adrBST root) {
    if (root != nullptr) {
        cout << root->info.kode_mk << " - "
             << root->info.nama_mk << endl;
        preorderBST(root->left);
        preorderBST(root->right);
    }
}

// Traversal Postorder
void postorderBST(adrBST root) {
    if (root != nullptr) {
        postorderBST(root->left);
        postorderBST(root->right);
        cout << root->info.kode_mk << " - "
             << root->info.nama_mk << endl;
    }
}
