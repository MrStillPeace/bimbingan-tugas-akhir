#include "BST.h"

void createTree(adrBST &root) {
    root = nullptr;
}

adrBST alokasiBST(adrMahasiswa mhs) {
    adrBST newNode = new NodeBST;
    newNode->info = mhs;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

void insertNodeBST(adrBST &root, adrBST newNode) {
    if (root == nullptr) {
        root = newNode;
    } else if (newNode->info->info.tanggalTarget < root->info->info.tanggalTarget) {
        insertNodeBST(root->left, newNode);
    } else {
        insertNodeBST(root->right, newNode);
    }
}

adrBST searchNodeBST(adrBST root, int tanggalTarget) {
    if (root == nullptr || root->info->info.tanggalTarget == tanggalTarget) {
        return root;
    } else if (tanggalTarget < root->info->info.tanggalTarget) {
        return searchNodeBST(root->left, tanggalTarget);
    } else {
        return searchNodeBST(root->right, tanggalTarget);
    }
}

adrBST searchExactBST(adrBST root, int tanggalTarget, string nim) {
    if (root == nullptr) {
        return nullptr;
    } else if (root->info->info.tanggalTarget == tanggalTarget && root->info->info.nim == nim) {
        return root;
    } else if (tanggalTarget < root->info->info.tanggalTarget) {
        return searchExactBST(root->left, tanggalTarget, nim);
    } else {
        return searchExactBST(root->right, tanggalTarget, nim);
    }
}

adrBST findMinBST(adrBST root) {
    adrBST curr = root;
    if (curr != nullptr) {
        while (curr->left != nullptr) {
            curr = curr->left;
        }
    }
    return curr;
}

adrBST findMaxBST(adrBST root) {
    adrBST curr = root;
    if (curr != nullptr) {
        while (curr->right != nullptr) {
            curr = curr->right;
        }
    }
    return curr;
}

void deleteNodeBST(adrBST &root, int tanggalTarget, string nim) {
    if (root != nullptr) {
        if (tanggalTarget < root->info->info.tanggalTarget) {
            deleteNodeBST(root->left, tanggalTarget, nim);
        } else if (tanggalTarget > root->info->info.tanggalTarget ||
                  (tanggalTarget == root->info->info.tanggalTarget && nim != root->info->info.nim)) {
            deleteNodeBST(root->right, tanggalTarget, nim);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                root = nullptr;
            } else if (root->left == nullptr) {
                adrBST temp = root;
                root = root->right;
                delete temp;
            } else if (root->right == nullptr) {
                adrBST temp = root;
                root = root->left;
                delete temp;
            } else {
                adrBST successor = findMinBST(root->right);
                root->info = successor->info;
                deleteNodeBST(root->right, successor->info->info.tanggalTarget, successor->info->info.nim);
            }
        }
    }
}

void printFormatTanggal(int tgl) {
    int tahun, bulan, hari;
    tahun = tgl / 10000;
    bulan = (tgl / 100) % 100;
    hari = tgl % 100;

    if (hari < 10) {
        cout << "0";
    }
    cout << hari << "-";
    if (bulan < 10) {
        cout << "0";
    }
    cout << bulan << "-" << tahun;
}

void printInOrder(adrBST root) {
    if (root != nullptr) {
        printInOrder(root->left);
        cout << "[";
        printFormatTanggal(root->info->info.tanggalTarget);
        cout << "] " << root->info->info.nim << " - " << root->info->info.nama
             << " | Judul: " << root->info->info.judulTA
             << " | Progres: " << root->info->info.progres << "%" << endl;
        printInOrder(root->right);
    }
}

void printPreOrder(adrBST root) {
    if (root != nullptr) {
        cout << "[";
        printFormatTanggal(root->info->info.tanggalTarget);
        cout << "] " << root->info->info.nim << " - " << root->info->info.nama << endl;
        printPreOrder(root->left);
        printPreOrder(root->right);
    }
}

void printPostOrder(adrBST root) {
    if (root != nullptr) {
        printPostOrder(root->left);
        printPostOrder(root->right);
        cout << "[";
        printFormatTanggal(root->info->info.tanggalTarget);
        cout << "] " << root->info->info.nim << " - " << root->info->info.nama << endl;
    }
}

int heightBST(adrBST root) {
    int kiri, kanan;
    if (root == nullptr) {
        return 0;
    } else {
        kiri = heightBST(root->left);
        kanan = heightBST(root->right);
        if (kiri > kanan) {
            return 1 + kiri;
        } else {
            return 1 + kanan;
        }
    }
}

int countNodeBST(adrBST root) {
    if (root == nullptr) {
        return 0;
    } else {
        return 1 + countNodeBST(root->left) + countNodeBST(root->right);
    }
}

void tampilByTanggalBST(adrBST root, int tanggalTarget, bool &ada) {
    if (root != nullptr) {
        if (tanggalTarget < root->info->info.tanggalTarget) {
            tampilByTanggalBST(root->left, tanggalTarget, ada);
        } else if (tanggalTarget > root->info->info.tanggalTarget) {
            tampilByTanggalBST(root->right, tanggalTarget, ada);
        } else {
            ada = true;
            cout << "- " << root->info->info.nim << " | " << root->info->info.nama
                 << " | " << root->info->info.judulTA
                 << " (" << root->info->info.progres << "%)" << endl;
            tampilByTanggalBST(root->right, tanggalTarget, ada);
        }
    }
}