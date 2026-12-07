#include "MLL.h"

void createListDosen(ListDosen &LD){
/* I.S. sembarang
   F.S. terbentuk ListDosen kosong dengan LD.first = nullptr */
    LD.first = nullptr;
}

void createListMahasiswa(ListMahasiswa &LM){
/* I.S. sembarang
   F.S. terbentuk ListMahasiswa kosong dengan LM.first = nullptr */
    LM.first = nullptr;
}

adrDosen alokasiDosen(DataDosen x){
/* I.S. x terdefinisi
   F.S. mengembalikan alamat ElmDosen baru dengan info = x, relasi.first = nullptr, dan next = nullptr */
    adrDosen P = new ElmDosen;
    P->info = x;
    P->relasi.first = nullptr;
    P->next = nullptr;
    return P;
}

adrMahasiswa alokasiMahasiswa(DataMahasiswa x){
/* I.S. x terdefinisi
   F.S. mengembalikan alamat ElmMahasiswa baru dengan info = x dan next = nullptr */
    adrMahasiswa P = new ElmMahasiswa;
    P->info = x;
    P->next = nullptr;
    return P;
}

adrRelasi alokasiRelasi(adrMahasiswa targetMhs, int peran){
/* I.S. targetMhs terdefinisi (menunjuk node valid di ListMahasiswa), peran bernilai 1 atau 2
   F.S. mengembalikan alamat ElmRelasi baru dengan targetMhs, peran terisi, dan next = nullptr */
    adrRelasi R = new ElmRelasi;
    R->targetMhs = targetMhs;
    R->peran = peran;
    R->next = nullptr;
    return R;
}

void insertLastDosen(ListDosen &LD, adrDosen P){
/* I.S. LD terdefinisi (mungkin kosong), P terdefinisi
   F.S. P disisipkan sebagai elemen paling akhir pada ListDosen */

    if (LD.first == nullptr) {
        LD.first = P;
    } else {
        adrDosen last = LD.first;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = P;
    }

}

void insertFirstMahasiswa(ListMahasiswa &LM, adrMahasiswa P){
/* I.S. LM terdefinisi (mungkin kosong), P terdefinisi
   F.S. P disisipkan sebagai elemen paling awal pada ListMahasiswa */

    if (LM.first == nullptr) {
        LM.first = P;
    } else {
        P->next = LM.first;
        LM.first = P;
    }

}

