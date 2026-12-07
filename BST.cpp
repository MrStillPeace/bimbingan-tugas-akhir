# include "BST.h"

void createTree(adrBST &root){
    root = nullptr;
}

adrBST alokasiBST(adrMahasiswa mhs){
    adrBST newNode = new NodeBST;
    newNode->info = mhs;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

void insertNodeBST(adrBST &root, adrBST newNode){
    if(root == nullptr){
        root = newNode;
    }else if(newNode->info->info.tanggalTarget < root->info->info.tanggalTarget){
        insertNodeBST(root->left, newNode);
    }else{
        insertNodeBST(root->right, newNode);
    }
}

adrBST searchNodeBST(adrBST root, int tanggalTarget){
    if(root == nullptr || root->info->info.tanggalTarget == tanggalTarget){
        return root;
    }else if(tanggalTarget < root->info->info.tanggalTarget){
        return searchNodeBST(root->left, tanggalTarget);
    }else{
        return searchNodeBST(root->right, tanggalTarget);
    }
}

adrBST searchExactBST(adrBST root, int tanggalTarget, string nim){
    if(root == nullptr){
        return nullptr;
    }else if(root->info->info.tanggalTarget == tanggalTarget && root->info->info.nim == nim){
        return root;
    }else if(tanggalTarget < root->info->info.tanggalTarget){
        return searchExactBST(root->left, tanggalTarget, nim);
    }else{
        return searchExactBST(root->right, tanggalTarget, nim);
    }
}

void deleteNodeBST(adrBST &root, int tanggalTarget, string nim){
    if(root != nullptr){
        if(tanggalTarget < root->info->info.tanggalTarget){
            deleteNodeBST(root->left, tanggalTarget, nim);
        }else if(tanggalTarget > root->info->info.tanggalTarget || (tanggalTarget == root->info->info.tanggalTarget && nim != root->info->info.nim)){
            deleteNodeBST(root->right, tanggalTarget, nim);
        }else{
            if(root->left == nullptr && root->right == nullptr){
                delete root;
                root = nullptr;
            }else if(root->left == nullptr){
                adrBST temp = root;
                root = root->right;
                delete temp;
            }else if(root->right == nullptr){
                adrBST temp = root;
                root = root->left;
                delete temp;
            }else{
                adrBST successor = findMinBST(root->right);
                root->info = successor->info;
                deleteNodeBST(root->right, successor->info->info.tanggalTarget, successor->info->info.nim);
            }
        }
    }
}