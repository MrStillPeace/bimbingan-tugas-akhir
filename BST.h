#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "MLL.h"

typedef struct NodeBST *adrBST;

struct NodeBST {
    adrMahasiswa info;
    adrBST left;
    adrBST right;
};

void createTree(adrBST &root);
adrBST alokasiBST(adrMahasiswa mhs);
void insertNodeBST(adrBST &root, adrBST newNode);
adrBST searchNodeBST(adrBST root, int tanggalTarget);
adrBST searchExactBST(adrBST root, int tanggalTarget, string nim);
void deleteNodeBST(adrBST &root, int tanggalTarget, string nim);
void printInOrder(adrBST root);
void printPreOrder(adrBST root);
void printPostOrder(adrBST root);
adrBST findMinBST(adrBST root);
adrBST findMaxBST(adrBST root);
int heightBST(adrBST root);
int countNodeBST(adrBST root);
void tampilByTanggalBST(adrBST root, int tanggalTarget, bool &ada);
void printFormatTanggal(int tgl);

#endif // BST_H_INCLUDED