#ifndef FEATURES_H_INCLUDED
#define FEATURES_H_INCLUDED

#include "MLL.h"
#include "BST.h"

bool tambahMahasiswaLengkap(ListMahasiswa &LM, adrBST &root, DataMahasiswa data);
/* I.S. LM dan root terdefinisi (mungkin kosong), data terdefinisi
   F.S. jika NIM belum ada dan progres 0..100, node mahasiswa disisipkan ke LM (insertFirst) dan BST, mengembalikan true; jika tidak valid mengembalikan false */

bool hapusMahasiswaLengkap(ListDosen &LD, ListMahasiswa &LM, adrBST &root, string nim);
/* I.S. LD, LM, root terdefinisi, nim terdefinisi
   F.S. jika NIM ditemukan, node dihapus dari BST terlebih dahulu lalu dihapus beserta seluruh relasinya dari MLL, mengembalikan true; jika tidak ditemukan mengembalikan false */

bool ubahTargetSidangLengkap(ListMahasiswa &LM, adrBST &root, string nim, int tanggalBaru);
/* I.S. LM, root terdefinisi, nim dan tanggalBaru (YYYYMMDD) terdefinisi
   F.S. jika NIM ditemukan, node BST lama dihapus, tanggalTarget diupdate ke tanggalBaru, lalu node BST baru diinsert ulang dan mengembalikan true; jika tidak ditemukan mengembalikan false */

// Fungsi Khusus Wajib

bool tetapkanPembimbing(ListDosen &LD, ListMahasiswa LM, string nip, string nim, int peran);
/* I.S. LD dan LM terdefinisi, nip, nim, dan peran (1 atau 2) terdefinisi
   F.S. jika 6 syarat validasi terpenuhi, relasi baru ditambahkan ke D->relasi dan mengembalikan true; jika gagal mengembalikan false */

bool updateProgresMahasiswa(ListMahasiswa &LM, string nim, int progresBaru);
/* I.S. LM terdefinisi, nim dan progresBaru terdefinisi
   F.S. jika NIM ditemukan dan 0 <= progresBaru <= 100, info.progres diperbarui dan mengembalikan true; jika gagal mengembalikan false */

void tampilkanMahasiswaSiapSidang(ListMahasiswa LM);
/* I.S. LM terdefinisi (mungkin kosong)
   F.S. menampilkan seluruh mahasiswa dengan progres == 100 */

void tampilkanSidangSebelumTanggal(adrBST root, ListDosen LD, int batasTanggal, bool &ada);
/* I.S. root dan LD terdefinisi, batasTanggal (YYYYMMDD) terdefinisi, ada diinisialisasi false dari pemanggil
   F.S. menampilkan mahasiswa dengan tanggalTarget < batasTanggal secara In-Order beserta kedua pembimbingnya; ada bernilai true jika minimal 1 data tampil */

void tampilkanDosenTerbanyak(ListDosen LD);
/* I.S. LD terdefinisi (mungkin kosong)
   F.S. menampilkan seluruh dosen yang memiliki jumlah mahasiswa bimbingan terbanyak */

void tampilkanDosenKuotaTersedia(ListDosen LD);
/* I.S. LD terdefinisi (mungkin kosong)
   F.S. menampilkan seluruh dosen yang countMhsByDosen(D) < kuotaBimbingan beserta sisa kuotanya */

// Fitur Saran

void tampilkanMahasiswaMelewatiTarget(adrBST root, ListDosen LD, int tanggalHariIni, bool &ada);
/* I.S. root dan LD terdefinisi, tanggalHariIni (YYYYMMDD) terdefinisi, ada diinisialisasi false dari pemanggil
   F.S. menampilkan mahasiswa dengan tanggalTarget < tanggalHariIni dan progres < 100 beserta kedua pembimbingnya; ada bernilai true jika ditemukan */

void rekomendasiPembimbing(ListDosen LD, string kelompokKeahlian);
/* I.S. LD terdefinisi, kelompokKeahlian terdefinisi
   F.S. menampilkan dosen pada kelompokKeahlian tersebut yang masih memiliki sisa kuota bimbingan */

// DEMO

void loadDummyData(ListDosen &LD, ListMahasiswa &LM, adrBST &root);
/* I.S. LD, LM, dan root terdefinisi
   F.S. mengisi 4-5 dosen, 6 mahasiswa (termasuk 2 mahasiswa dengan tanggalTarget sama), serta relasi bimbingan N-to-M */

#endif // FEATURES_H_INCLUDED