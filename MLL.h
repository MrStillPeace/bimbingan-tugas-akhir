#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

struct DataDosen {
    string nip;
    string nama;
    string kelompokKeahlian;
    int kuotaBimbingan;
};

struct DataMahasiswa {
    string nim;
    string nama;
    string judulTA;
    int progres;
    int tanggalTarget;
};

typedef struct ElmDosen *adrDosen;
typedef struct ElmMahasiswa *adrMahasiswa;
typedef struct ElmRelasi *adrRelasi;

struct ElmRelasi {
    int peran;
    adrMahasiswa targetMhs;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

struct ElmDosen {
    DataDosen info;
    ListRelasi relasi;
    adrDosen next;
};

struct ListDosen {
    adrDosen first;
};

struct ElmMahasiswa {
    DataMahasiswa info;
    adrMahasiswa next;
};

struct ListMahasiswa {
    adrMahasiswa first;
};

void createListDosen(ListDosen &LD);
/* I.S. sembarang
   F.S. terbentuk ListDosen kosong dengan LD.first = nullptr */

void createListMahasiswa(ListMahasiswa &LM);
/* I.S. sembarang
   F.S. terbentuk ListMahasiswa kosong dengan LM.first = nullptr */

adrDosen alokasiDosen(DataDosen x);
/* I.S. x terdefinisi
   F.S. mengembalikan alamat ElmDosen baru dengan info = x, relasi.first = nullptr, dan next = nullptr */

adrMahasiswa alokasiMahasiswa(DataMahasiswa x);
/* I.S. x terdefinisi
   F.S. mengembalikan alamat ElmMahasiswa baru dengan info = x dan next = nullptr */

adrRelasi alokasiRelasi(adrMahasiswa targetMhs, int peran);
/* I.S. targetMhs terdefinisi (menunjuk node valid di ListMahasiswa), peran bernilai 1 atau 2
   F.S. mengembalikan alamat ElmRelasi baru dengan targetMhs, peran terisi, dan next = nullptr */

void insertLastDosen(ListDosen &LD, adrDosen P);
/* I.S. LD terdefinisi (mungkin kosong), P terdefinisi
   F.S. P disisipkan sebagai elemen paling akhir pada ListDosen */

void insertFirstMahasiswa(ListMahasiswa &LM, adrMahasiswa P);
/* I.S. LM terdefinisi (mungkin kosong), P terdefinisi
   F.S. P disisipkan sebagai elemen paling awal pada ListMahasiswa */

void insertLastRelasi(adrDosen &D, adrRelasi R);
/* I.S. D terdefinisi (tidak nullptr), R terdefinisi
   F.S. R disisipkan sebagai elemen paling akhir pada D->relasi */

adrDosen searchDosen(ListDosen LD, string nip);
/* I.S. LD terdefinisi (mungkin kosong), nip terdefinisi
   F.S. mengembalikan alamat ElmDosen dengan NIP sesuai, atau nullptr jika tidak ditemukan */

adrMahasiswa searchMahasiswa(ListMahasiswa LM, string nim);
/* I.S. LM terdefinisi (mungkin kosong), nim terdefinisi
   F.S. mengembalikan alamat ElmMahasiswa dengan NIM sesuai, atau nullptr jika tidak ditemukan */

adrRelasi searchRelasi(adrDosen D, string nim);
/* I.S. D terdefinisi (tidak nullptr), nim terdefinisi
   F.S. mengembalikan alamat ElmRelasi pada D->relasi yang menunjuk ke NIM sesuai, atau nullptr jika tidak ada */

bool isConnected(ListDosen LD, string nip, string nim);
/* I.S. LD terdefinisi, nip dan nim terdefinisi
   F.S. mengembalikan true jika dosen dengan NIP tersebut memiliki relasi ke mahasiswa dengan NIM tersebut, false jika tidak */

bool isPeranTerpakai(ListDosen LD, string nim, int peran);
/* I.S. LD terdefinisi, nim dan peran (1 atau 2) terdefinisi
   F.S. mengembalikan true jika mahasiswa NIM sudah memiliki pembimbing dengan peran tersebut di seluruh LD, false jika belum */

void deleteRelasi(adrDosen &D, string nim);
/* I.S. D terdefinisi (tidak nullptr), nim terdefinisi
   F.S. jika ada relasi menuju NIM pada D->relasi, node ElmRelasi dilepas dan didealokasi (node ElmMahasiswa tetap utuh) */

void deleteDosen(ListDosen &LD, string nip);
/* I.S. LD terdefinisi, nip terdefinisi
   F.S. jika dosen ditemukan, seluruh ElmRelasi miliknya didealokasi (tanpa menghapus ElmMahasiswa), lalu ElmDosen dilepas dan didealokasi dari LD */

void deleteMahasiswa(ListDosen &LD, ListMahasiswa &LM, string nim);
/* I.S. LD dan LM terdefinisi, nim terdefinisi
   F.S. seluruh relasi menuju NIM pada semua dosen di LD dihapus, lalu ElmMahasiswa dilepas dan didealokasi dari LM */

void showAllDosenWithMhs(ListDosen LD);
/* I.S. LD terdefinisi (mungkin kosong)
   F.S. menampilkan seluruh data dosen beserta daftar mahasiswa bimbingan dan peran masing-masing */

void showAllMhsWithDosen(ListDosen LD, ListMahasiswa LM);
/* I.S. LD dan LM terdefinisi (mungkin kosong)
   F.S. menampilkan seluruh data mahasiswa beserta Pembimbing 1 dan Pembimbing 2 yang membimbingnya */

void showPembimbingByMhs(ListDosen LD, string nim);
/* I.S. LD terdefinisi, nim terdefinisi
   F.S. menampilkan nama Pembimbing 1 dan Pembimbing 2 milik mahasiswa dengan NIM tersebut */

int countMhsByDosen(adrDosen D);
/* I.S. D terdefinisi
   F.S. mengembalikan jumlah node ElmRelasi pada D->relasi (0 jika D == nullptr atau belum membimbing) */

int countDosenByMhs(ListDosen LD, string nim);
/* I.S. LD terdefinisi, nim terdefinisi
   F.S. mengembalikan jumlah dosen di LD yang membimbing mahasiswa dengan NIM tersebut (0, 1, atau 2) */

#endif