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
/* I.S. root sembarang
   F.S. terbentuk BST kosong (root = nullptr) */

adrBST alokasiBST(adrMahasiswa mhs);
/* I.S. mhs terdefinisi (alamat ElmMahasiswa valid)
   F.S. mengembalikan alamat NodeBST baru dengan info = mhs, left = nullptr, right = nullptr */

void insertNodeBST(adrBST &root, adrBST newNode);
/* I.S. root mungkin kosong, newNode sudah dialokasi
   F.S. newNode disisipkan ke BST berdasar tanggalTarget (key kembar masuk ke subtree kanan) */

adrBST searchNodeBST(adrBST root, int tanggalTarget);
/* I.S. root mungkin kosong, tanggalTarget terdefinisi
   F.S. mengembalikan alamat node pertama dengan tanggalTarget sesuai, atau nullptr jika tidak ada */

adrBST searchExactBST(adrBST root, int tanggalTarget, string nim);
/* I.S. root mungkin kosong, tanggalTarget dan nim terdefinisi
   F.S. mengembalikan alamat node spesifik dengan tanggalTarget dan nim sesuai, atau nullptr jika tidak ada */

void deleteNodeBST(adrBST &root, int tanggalTarget, string nim);
/* I.S. root mungkin kosong, tanggalTarget dan nim terdefinisi
   F.S. NodeBST yang sesuai dihapus (kasus daun, 1 anak, 2 anak) tanpa menghapus adrMahasiswa */

void printInOrder(adrBST root);
/* I.S. root mungkin kosong
   F.S. menampilkan seluruh jadwal sidang secara In-Order (tanggal paling awal ke akhir) */

void printPreOrder(adrBST root);
/* I.S. root mungkin kosong
   F.S. menampilkan seluruh jadwal sidang secara Pre-Order */

void printPostOrder(adrBST root);
/* I.S. root mungkin kosong
   F.S. menampilkan seluruh jadwal sidang secara Post-Order */

adrBST findMinBST(adrBST root);
/* I.S. root mungkin kosong
   F.S. mengembalikan alamat node dengan tanggalTarget paling awal, atau nullptr jika kosong */

adrBST findMaxBST(adrBST root);
/* I.S. root mungkin kosong
   F.S. mengembalikan alamat node dengan tanggalTarget paling akhir, atau nullptr jika kosong */

int heightBST(adrBST root);
/* I.S. root mungkin kosong
   F.S. mengembalikan tinggi BST (0 jika kosong, 1 jika hanya root) */

int countNodeBST(adrBST root);
/* I.S. root mungkin kosong
   F.S. mengembalikan total jumlah node pada BST */

void tampilByTanggalBST(adrBST root, int tanggalTarget, bool &ada);
/* I.S. root mungkin kosong, tanggalTarget terdefinisi, ada bernilai awal false
   F.S. menampilkan semua mahasiswa dengan tanggalTarget sesuai; ada = true jika ditemukan */

void printFormatTanggal(int tgl);
/* I.S. tgl berformat YYYYMMDD
   F.S. mencetak tanggal dalam format DD-MM-YYYY ke layar */

#endif // BST_H_INCLUDED