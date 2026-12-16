#include "Features.h"

// HELPER INTERNAL

string toUpperStr(string s) {
/* I.S. s terdefinisi
   F.S. mengembalikan salinan string s dalam huruf kapital */
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = s[i] - ('a' - 'A');
        }
    }
    return s;
}

// MLL & BST

bool tambahMahasiswaLengkap(ListMahasiswa &LM, adrBST &root, DataMahasiswa data) {
/* I.S. LM dan root terdefinisi (mungkin kosong), data terdefinisi
   F.S. jika NIM belum ada dan progres 0..100, node mahasiswa disisipkan ke LM (insertFirst) dan BST, mengembalikan true; jika tidak valid mengembalikan false */
    if (data.nim == "" || data.progres < 0 || data.progres > 100 || data.tanggalTarget <= 0) {
        return false;
    }
    if (searchMahasiswa(LM, data.nim) != nullptr) {
        return false;
    }

    adrMahasiswa mhs = alokasiMahasiswa(data);
    if (mhs != nullptr) {
        insertFirstMahasiswa(LM, mhs);
        adrBST nodeTree = alokasiBST(mhs);
        insertNodeBST(root, nodeTree);
        return true;
    }
    return false;
}

bool hapusMahasiswaLengkap(ListDosen &LD, ListMahasiswa &LM, adrBST &root, string nim) {
/* I.S. LD, LM, root terdefinisi, nim terdefinisi
   F.S. jika NIM ditemukan, node dihapus dari BST terlebih dahulu lalu dihapus beserta seluruh relasinya dari MLL, mengembalikan true; jika tidak ditemukan mengembalikan false */
    adrMahasiswa mhs = searchMahasiswa(LM, nim);
    if (mhs != nullptr) {
        // Wajib hapus dari BST lebih dulu sebelum dealokasi node di MLL agar tidak dangling pointer
        deleteNodeBST(root, mhs->info.tanggalTarget, nim);
        deleteMahasiswa(LD, LM, nim);
        return true;
    }
    return false;
}

bool ubahTargetSidangLengkap(ListMahasiswa &LM, adrBST &root, string nim, int tanggalBaru) {
/* I.S. LM, root terdefinisi, nim dan tanggalBaru (YYYYMMDD) terdefinisi
   F.S. jika NIM ditemukan, node BST lama dihapus, tanggalTarget diupdate ke tanggalBaru, lalu node BST baru diinsert ulang dan mengembalikan true; jika tidak ditemukan mengembalikan false */
    adrMahasiswa mhs = searchMahasiswa(LM, nim);
    if (mhs != nullptr && tanggalBaru > 0) {
        int tanggalLama = mhs->info.tanggalTarget;
        deleteNodeBST(root, tanggalLama, nim);
        mhs->info.tanggalTarget = tanggalBaru;
        adrBST nodeBaru = alokasiBST(mhs);
        insertNodeBST(root, nodeBaru);
        return true;
    }
    return false;
}

// FUNGSI WAJIB

bool tetapkanPembimbing(ListDosen &LD, ListMahasiswa LM, string nip, string nim, int peran) {
/* I.S. LD dan LM terdefinisi, nip, nim, dan peran (1 atau 2) terdefinisi
   F.S. jika 6 syarat validasi terpenuhi, relasi baru ditambahkan ke D->relasi dan mengembalikan true; jika gagal mengembalikan false */
    adrDosen D = searchDosen(LD, nip);
    adrMahasiswa M = searchMahasiswa(LM, nim);

    // 1. Dosen dan Mahasiswa harus ada
    if (D == nullptr || M == nullptr) {
        return false;
    }
    // 2. Peran harus 1 (Pembimbing 1) atau 2 (Pembimbing 2)
    if (peran != 1 && peran != 2) {
        return false;
    }
    // 3. Dosen yang sama tidak boleh membimbing mahasiswa yang sama dua kali
    if (isConnected(LD, nip, nim)) {
        return false;
    }
    // 4. Kuota bimbingan dosen harus masih tersedia
    if (countMhsByDosen(D) >= D->info.kuotaBimbingan) {
        return false;
    }
    // 5. Satu mahasiswa maksimal memiliki 2 dosen pembimbing
    if (countDosenByMhs(LD, nim) >= 2) {
        return false;
    }
    // 6. Peran tersebut belum terisi pada mahasiswa terkait
    if (isPeranTerpakai(LD, nim, peran)) {
        return false;
    }

    adrRelasi R = alokasiRelasi(M, peran);
    if (R != nullptr) {
        insertLastRelasi(D, R);
        return true;
    }
    return false;
}

bool updateProgresMahasiswa(ListMahasiswa &LM, string nim, int progresBaru) {
/* I.S. LM terdefinisi, nim dan progresBaru terdefinisi
   F.S. jika NIM ditemukan dan 0 <= progresBaru <= 100, info.progres diperbarui dan mengembalikan true; jika gagal mengembalikan false */
    adrMahasiswa mhs = searchMahasiswa(LM, nim);
    if (mhs != nullptr && progresBaru >= 0 && progresBaru <= 100) {
        mhs->info.progres = progresBaru;
        return true;
    }
    return false;
}

void tampilkanMahasiswaSiapSidang(ListMahasiswa LM) {
/* I.S. LM terdefinisi (mungkin kosong)
   F.S. menampilkan seluruh mahasiswa dengan progres == 100 */
    adrMahasiswa P = LM.first;
    int jumlah = 0;

    while (P != nullptr) {
        if (P->info.progres == 100) {
            jumlah++;
            cout << jumlah << ". [" << P->info.nim << "] " << P->info.nama << endl;
            cout << "   Judul TA      : " << P->info.judulTA << endl;
            cout << "   Progres       : " << P->info.progres << "%" << endl;
            cout << "   Target Sidang : ";
            printFormatTanggal(P->info.tanggalTarget);
            cout << endl;
        }
        P = P->next;
    }

    if (jumlah == 0) {
        cout << "Belum ada mahasiswa yang siap sidang (progres 100%)." << endl;
    }
}

void tampilkanSidangSebelumTanggal(adrBST root, ListDosen LD, int batasTanggal, bool &ada) {
/* I.S. root dan LD terdefinisi, batasTanggal (YYYYMMDD) terdefinisi, ada diinisialisasi false dari pemanggil
   F.S. menampilkan mahasiswa dengan tanggalTarget < batasTanggal secara In-Order beserta kedua pembimbingnya; ada bernilai true jika minimal 1 data tampil */
    if (root != nullptr) {
        tampilkanSidangSebelumTanggal(root->left, LD, batasTanggal, ada);

        if (root->info != nullptr && root->info->info.tanggalTarget < batasTanggal) {
            ada = true;
            cout << "NIM           : " << root->info->info.nim << endl;
            cout << "Nama          : " << root->info->info.nama << endl;
            cout << "Judul TA      : " << root->info->info.judulTA << endl;
            cout << "Progres       : " << root->info->info.progres << "%" << endl;
            cout << "Target Sidang : ";
            printFormatTanggal(root->info->info.tanggalTarget);
            cout << endl;
            showPembimbingByMhs(LD, root->info->info.nim);
            cout << "---------------------------------------------------------" << endl;
            tampilkanSidangSebelumTanggal(root->right, LD, batasTanggal, ada);
        }
    }
}

void tampilkanDosenTerbanyak(ListDosen LD) {
/* I.S. LD terdefinisi (mungkin kosong)
   F.S. menampilkan seluruh dosen yang memiliki jumlah mahasiswa bimbingan terbanyak */
    if (LD.first == nullptr) {
        cout << "Data dosen masih kosong." << endl;
        return;
    }

    int maxBimbingan = -1;
    adrDosen P = LD.first;
    while (P != nullptr) {
        int jml = countMhsByDosen(P);
        if (jml > maxBimbingan) {
            maxBimbingan = jml;
        }
        P = P->next;
    }

    cout << "Jumlah bimbingan terbanyak saat ini: " << maxBimbingan << " mahasiswa" << endl;
    int nomor = 0;
    P = LD.first;
    while (P != nullptr) {
        int jml = countMhsByDosen(P);
        if (jml == maxBimbingan) {
            nomor++;
            cout << nomor << ". [" << P->info.nip << "] " << P->info.nama
                 << " | KK: " << P->info.kelompokKeahlian
                 << " | Bimbingan: " << jml << "/" << P->info.kuotaBimbingan << endl;
        }
        P = P->next;
    }
}

void tampilkanDosenKuotaTersedia(ListDosen LD) {
/* I.S. LD terdefinisi (mungkin kosong)
   F.S. menampilkan seluruh dosen yang countMhsByDosen(D) < kuotaBimbingan beserta sisa kuotanya */
    if (LD.first == nullptr) {
        cout << "Data dosen masih kosong." << endl;
        return;
    }

    adrDosen P = LD.first;
    int jumlahTersedia = 0;
    while (P != nullptr) {
        int terpakai = countMhsByDosen(P);
        if (terpakai < P->info.kuotaBimbingan) {
            int sisa = P->info.kuotaBimbingan - terpakai;
            jumlahTersedia++;
            cout << jumlahTersedia << ". [" << P->info.nip << "] " << P->info.nama
                 << " | KK: " << P->info.kelompokKeahlian
                 << " | Terpakai: " << terpakai << "/" << P->info.kuotaBimbingan
                 << " | Sisa Kuota: " << sisa << endl;
        }
        P = P->next;
    }

    if (jumlahTersedia == 0) {
        cout << "Seluruh dosen sudah mencapai kuota maksimal bimbingan." << endl;
    }
}

// FITUR SARAN

void tampilkanMahasiswaMelewatiTarget(adrBST root, ListDosen LD, int tanggalHariIni, bool &ada) {
/* I.S. root dan LD terdefinisi, tanggalHariIni (YYYYMMDD) terdefinisi, ada diinisialisasi false dari pemanggil
   F.S. menampilkan mahasiswa dengan tanggalTarget < tanggalHariIni dan progres < 100 beserta kedua pembimbingnya; ada bernilai true jika ditemukan */
    if (root != nullptr) {
        tampilkanMahasiswaMelewatiTarget(root->left, LD, tanggalHariIni, ada);

        if (root->info != nullptr && root->info->info.tanggalTarget < tanggalHariIni) {
            if (root->info->info.progres < 100) {
                ada = true;
                cout << "NIM           : " << root->info->info.nim << endl;
                cout << "Nama          : " << root->info->info.nama << endl;
                cout << "Judul TA      : " << root->info->info.judulTA << endl;
                cout << "Progres       : " << root->info->info.progres << "% (Belum Siap Sidang)" << endl;
                cout << "Target Sidang : ";
                printFormatTanggal(root->info->info.tanggalTarget);
                cout << endl;
                showPembimbingByMhs(LD, root->info->info.nim);
                cout << "---------------------------------------------------------" << endl;
            }
            tampilkanMahasiswaMelewatiTarget(root->right, LD, tanggalHariIni, ada);
        }
    }
}

void rekomendasiPembimbing(ListDosen LD, string kelompokKeahlian) {
/* I.S. LD terdefinisi, kelompokKeahlian terdefinisi
   F.S. menampilkan dosen pada kelompokKeahlian tersebut yang masih memiliki sisa kuota bimbingan */
    if (LD.first == nullptr) {
        cout << "Data dosen masih kosong." << endl;
        return;
    }

    string targetKK = toUpperStr(kelompokKeahlian);
    adrDosen P = LD.first;
    int jumlahRekomendasi = 0;

    while (P != nullptr) {
        int terpakai = countMhsByDosen(P);
        if (toUpperStr(P->info.kelompokKeahlian) == targetKK && terpakai < P->info.kuotaBimbingan) {
            int sisa = P->info.kuotaBimbingan - terpakai;
            jumlahRekomendasi++;
            cout << jumlahRekomendasi << ". [" << P->info.nip << "] " << P->info.nama
                 << " | KK: " << P->info.kelompokKeahlian
                 << " | Sisa Kuota: " << sisa << " (Terpakai " << terpakai << "/" << P->info.kuotaBimbingan << ")" << endl;
        }
        P = P->next;
    }

    if (jumlahRekomendasi == 0) {
        cout << "Tidak ada dosen pada KK \"" << kelompokKeahlian << "\" yang masih memiliki kuota tersedia." << endl;
    }
}

// UNTUK DEMO

void loadDummyData(ListDosen &LD, ListMahasiswa &LM, adrBST &root) {
/* I.S. LD, LM, dan root terdefinisi
   F.S. mengisi 4-5 dosen, 6 mahasiswa (termasuk 2 mahasiswa dengan tanggalTarget sama), serta relasi bimbingan N-to-M */
    DataDosen daftarDosen[5] = {
        {"D001", "Dr. Budi Santoso, M.T.", "ICM", 3},
        {"D002", "Dr. Siti Aminah, S.T., M.Kom.", "SIDE", 2},
        {"D003", "Ahmad Fauzi, S.Kom., M.T.", "RPL", 3},
        {"D004", "Rina Kusuma, S.T., M.Sc.", "TELE", 2},
        {"D005", "Dr. Hendra Wijaya, M.Kom.", "ICM", 3}
    };

    for (int i = 0; i < 5; i++) {
        if (searchDosen(LD, daftarDosen[i].nip) == nullptr) {
            insertLastDosen(LD, alokasiDosen(daftarDosen[i]));
        }
    }

    // Urutan insert membentuk BST seimbang (root 20261215 punya anak kiri & kanan) + key kembar 20261220
    DataMahasiswa daftarMhs[6] = {
        {"103012500001", "Rafi Pratama", "Deteksi Anomali Jaringan Berbasis Machine Learning", 100, 20261215},
        {"103012500002", "Nadia Putri", "Sistem Rekomendasi Jalur Evakuasi Kampus", 75, 20261205},
        {"103012500003", "Dimas Saputra", "Optimasi Query pada Basis Data Terdistribusi", 85, 20261220},
        {"103012500004", "Aulia Rahma", "Analisis Sentimen Ulasan Layanan Publik", 60, 20261220},
        {"103012500005", "Fajar Nugroho", "Monitoring Kualitas Udara Berbasis IoT LoRa", 50, 20261210},
        {"103012500006", "Salsaabila Azzahra", "Pengembangan Aplikasi Manajemen Tugas Akhir", 100, 20261228}
    };

    for (int i = 0; i < 6; i++) {
        tambahMahasiswaLengkap(LM, root, daftarMhs[i]);
    }

    // Relasi N-to-M (D002 sengaja dibuat penuh 2/2 untuk uji TC-01, Mhs 5 hanya 1 pembimbing untuk demo tambah pembimbing)
    tetapkanPembimbing(LD, LM, "D001", "103012500001", 1);
    tetapkanPembimbing(LD, LM, "D002", "103012500001", 2);

    tetapkanPembimbing(LD, LM, "D001", "103012500002", 1);
    tetapkanPembimbing(LD, LM, "D002", "103012500002", 2);

    tetapkanPembimbing(LD, LM, "D001", "103012500003", 1);
    tetapkanPembimbing(LD, LM, "D003", "103012500003", 2);

    tetapkanPembimbing(LD, LM, "D003", "103012500004", 1);
    tetapkanPembimbing(LD, LM, "D004", "103012500004", 2);

    tetapkanPembimbing(LD, LM, "D004", "103012500005", 1);

    tetapkanPembimbing(LD, LM, "D005", "103012500006", 1);
    tetapkanPembimbing(LD, LM, "D003", "103012500006", 2);
}