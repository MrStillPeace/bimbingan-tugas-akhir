#include <iostream>
#include <string>
#include "MLL.h"
#include "BST.h"
#include "Features.h"

using namespace std;

void tampilkanMenu(int &pilihan) {
    cout << "\n===========================================================" << endl;
    cout << "    SISTEM MANAJEMEN BIMBINGAN TUGAS AKHIR    " << endl;
    cout << "===========================================================" << endl;
    cout << "[A] MANAJEMEN DATA DASAR (MLL-01 & SINKRONISASI)" << endl;
    cout << " 1. Tambah Data Dosen" << endl;
    cout << " 2. Tambah Data Mahasiswa TA" << endl;
    cout << " 3. Hapus Data Dosen" << endl;
    cout << " 4. Hapus Data Mahasiswa TA" << endl;
    cout << " 5. Hapus Relasi Bimbingan Tertentu" << endl;
    cout << " 6. Cari/Cek Relasi" << endl;
    cout << " 7. Tampilkan Semua Dosen & Daftar Bimbingannya" << endl;
    cout << " 8. Tampilkan Semua Mahasiswa & Kedua Pembimbingnya" << endl;
    cout << "\n[B] OPERASI & STATISTIK JADWAL SIDANG (BST)" << endl;
    cout << " 9. Cari Jadwal Sidang Berdasarkan Tanggal (YYYYMMDD)" << endl;
    cout << "10. Ubah Tanggal Target Sidang" << endl;
    cout << "11. Traversal Jadwal Sidang" << endl;
    cout << "12. Statistik BST (Min, Max, Tinggi Pohon, Jumlah Node)" << endl;
    cout << "\n[C] FUNGSIONALITAS KHUSUS & SARAN" << endl;
    cout << "13. Tetapkan Pembimbing 1/2" << endl;
    cout << "14. Update Progres Mahasiswa & Lihat Mahasiswa Siap Sidang (100%)" << endl;
    cout << "15. Tampilkan Target Sidang Sebelum Tanggal Tertentu" << endl;
    cout << "16. Laporan Dosen Bimbingan Terbanyak & Kuota Masih Tersedia" << endl;
    cout << "17. [Saran] Cek Mahasiswa Melewati Target Sidang" << endl;
    cout << "18. [Saran] Rekomendasi Pembimbing Berdasarkan Kelompok Keahlian" << endl;
    cout << "\n[D] UTILITAS" << endl;
    cout << "99. Muat Data Dummy" << endl;
    cout << " 0. Keluar Program" << endl;
    cout << "===========================================================" << endl;
    cout << "Pilihan Anda: ";
    cin >> pilihan;
    cin.ignore(1000, '\n');
}

int main() {
    ListDosen LD;
    ListMahasiswa LM;
    adrBST root;

    createListDosen(LD);
    createListMahasiswa(LM);
    createTree(root);

    int pilihan = -1;

    while (pilihan != 0) {
        tampilkanMenu(pilihan);
        cout << endl;

        if (pilihan == 1) {
            DataDosen d;
            cout << "NIP               : ";
            getline(cin, d.nip);
            if (d.nip == "") {
                cout << "[GAGAL] NIP tidak boleh kosong." << endl;
            } else if (searchDosen(LD, d.nip) != nullptr) {
                cout << "[GAGAL] NIP dosen sudah terdaftar." << endl;
            } else {
                cout << "Nama Dosen        : ";
                getline(cin, d.nama);
                cout << "Kelompok Keahlian : ";
                getline(cin, d.kelompokKeahlian);
                cout << "Kuota Bimbingan   : ";
                cin >> d.kuotaBimbingan;
                if (d.kuotaBimbingan < 1) {
                    cout << "[GAGAL] Kuota bimbingan minimal 1." << endl;
                } else {
                    insertLastDosen(LD, alokasiDosen(d));
                    cout << "[BERHASIL] Data dosen ditambahkan ke ListDosen." << endl;
                }
            }
        } else if (pilihan == 2) {
            DataMahasiswa m;
            cout << "NIM                      : ";
            getline(cin, m.nim);
            cout << "Nama Mahasiswa           : ";
            getline(cin, m.nama);
            cout << "Judul TA                 : ";
            getline(cin, m.judulTA);
            cout << "Progres (0-100)          : ";
            cin >> m.progres;
            cout << "Target Sidang (YYYYMMDD) : ";
            cin >> m.tanggalTarget;

            if (tambahMahasiswaLengkap(LM, root, m)) {
                cout << "[BERHASIL] Mahasiswa ditambahkan ke ListMahasiswa dan BST." << endl;
            } else {
                cout << "[GAGAL] Cek kembali: NIM kosong/duplikat, progres di luar 0-100, atau tanggalTarget <= 0." << endl;
            }
        } else if (pilihan == 3) {
            string nip;
            cout << "Masukkan NIP Dosen yang akan dihapus: ";
            getline(cin, nip);
            if (searchDosen(LD, nip) != nullptr) {
                deleteDosen(LD, nip);
                cout << "[BERHASIL] Dosen dan seluruh relasinya dihapus (data mahasiswa tetap utuh)." << endl;
            } else {
                cout << "[GAGAL] Dosen dengan NIP " << nip << " tidak ditemukan." << endl;
            }
        } else if (pilihan == 4) {
            string nim;
            cout << "Masukkan NIM Mahasiswa yang akan dihapus: ";
            getline(cin, nim);
            if (hapusMahasiswaLengkap(LD, LM, root, nim)) {
                cout << "[BERHASIL] Mahasiswa dihapus dari BST, seluruh relasi, dan ListMahasiswa." << endl;
            } else {
                cout << "[GAGAL] Mahasiswa dengan NIM " << nim << " tidak ditemukan." << endl;
            }
        } else if (pilihan == 5) {
            string nip, nim;
            cout << "NIP Dosen     : ";
            getline(cin, nip);
            cout << "NIM Mahasiswa : ";
            getline(cin, nim);
            adrDosen D = searchDosen(LD, nip);
            if (D != nullptr && isConnected(LD, nip, nim)) {
                deleteRelasi(D, nim);
                cout << "[BERHASIL] Relasi bimbingan antara " << nip << " dan " << nim << " dihapus." << endl;
            } else {
                cout << "[GAGAL] Relasi bimbingan tersebut tidak ditemukan." << endl;
            }
        } else if (pilihan == 6) {
            int sub;
            cout << "1. Cari Dosen (NIP)" << endl;
            cout << "2. Cari Mahasiswa (NIM)" << endl;
            cout << "3. Cek Status Relasi (NIP & NIM)" << endl;
            cout << "Pilih sub-menu: ";
            cin >> sub;
            cin.ignore(1000, '\n');
            cout << endl;

            if (sub == 1) {
                string nip;
                cout << "Masukkan NIP Dosen: ";
                getline(cin, nip);
                adrDosen D = searchDosen(LD, nip);
                if (D != nullptr) {
                    cout << "NIP               : " << D->info.nip << endl;
                    cout << "Nama Dosen        : " << D->info.nama << endl;
                    cout << "Kelompok Keahlian : " << D->info.kelompokKeahlian << endl;
                    cout << "Bimbingan / Kuota : " << countMhsByDosen(D) << "/" << D->info.kuotaBimbingan << endl;
                } else {
                    cout << "[GAGAL] Dosen dengan NIP " << nip << " tidak ditemukan." << endl;
                }
            } else if (sub == 2) {
                string nim;
                cout << "Masukkan NIM Mahasiswa: ";
                getline(cin, nim);
                adrMahasiswa M = searchMahasiswa(LM, nim);
                if (M != nullptr) {
                    cout << "NIM           : " << M->info.nim << endl;
                    cout << "Nama          : " << M->info.nama << endl;
                    cout << "Judul TA      : " << M->info.judulTA << endl;
                    cout << "Progres       : " << M->info.progres << "%" << endl;
                    cout << "Target Sidang : ";
                    printFormatTanggal(M->info.tanggalTarget);
                    cout << endl;
                    showPembimbingByMhs(LD, nim);
                    cout << "Total Pembimbing : " << countDosenByMhs(LD, nim) << "/2" << endl;
                } else {
                    cout << "[GAGAL] Mahasiswa dengan NIM " << nim << " tidak ditemukan." << endl;
                }
            } else if (sub == 3) {
                string nip, nim;
                cout << "NIP Dosen     : ";
                getline(cin, nip);
                cout << "NIM Mahasiswa : ";
                getline(cin, nim);
                adrDosen D = searchDosen(LD, nip);
                adrMahasiswa M = searchMahasiswa(LM, nim);
                if (D == nullptr || M == nullptr) {
                    cout << "[GAGAL] Pastikan NIP dosen dan NIM mahasiswa keduanya terdaftar." << endl;
                } else if (isConnected(LD, nip, nim)) {
                    adrRelasi R = searchRelasi(D, nim);
                    cout << "[TERHUBUNG] " << D->info.nama << " membimbing " << M->info.nama
                         << " sebagai Pembimbing " << R->peran << "." << endl;
                } else {
                    cout << "[TIDAK TERHUBUNG] Tidak ada relasi antara dosen " << nip
                         << " dan mahasiswa " << nim << "." << endl;
                }
            } else {
                cout << "[PERINGATAN] Pilihan sub-menu tidak valid." << endl;
            }
        } else if (pilihan == 7) {
            showAllDosenWithMhs(LD);
        } else if (pilihan == 8) {
            showAllMhsWithDosen(LD, LM);
        } else if (pilihan == 9) {
            int sub;
            cout << "1. Tampilkan Semua Mahasiswa pada Tanggal Tertentu" << endl;
            cout << "2. Cari Spesifik (Tanggal + NIM)" << endl;
            cout << "Pilih sub-menu: ";
            cin >> sub;
            cin.ignore(1000, '\n');
            cout << endl;

            if (sub == 1) {
                int tgl;
                bool ada = false;
                cout << "Masukkan Tanggal Target (YYYYMMDD): ";
                cin >> tgl;
                cout << "\nJadwal Sidang Tanggal ";
                printFormatTanggal(tgl);
                cout << ":" << endl;
                tampilByTanggalBST(root, tgl, ada);
                if (!ada) {
                    cout << "Tidak ada mahasiswa dengan target sidang pada tanggal tersebut." << endl;
                }
            } else if (sub == 2) {
                int tgl;
                string nim;
                cout << "Masukkan Tanggal Target (YYYYMMDD): ";
                cin >> tgl;
                cin.ignore(1000, '\n');
                cout << "Masukkan NIM Mahasiswa            : ";
                getline(cin, nim);
                adrBST hasil = searchExactBST(root, tgl, nim);
                if (hasil != nullptr && hasil->info != nullptr) {
                    cout << "[DITEMUKAN]" << endl;
                    cout << "NIM           : " << hasil->info->info.nim << endl;
                    cout << "Nama          : " << hasil->info->info.nama << endl;
                    cout << "Judul TA      : " << hasil->info->info.judulTA << endl;
                    cout << "Progres       : " << hasil->info->info.progres << "%" << endl;
                    cout << "Target Sidang : ";
                    printFormatTanggal(hasil->info->info.tanggalTarget);
                    cout << endl;
                } else {
                    cout << "[GAGAL] Data jadwal dengan tanggal dan NIM tersebut tidak ditemukan." << endl;
                }
            } else {
                cout << "[PERINGATAN] Pilihan sub-menu tidak valid." << endl;
            }
        } else if (pilihan == 10) {
            string nim;
            int tanggalBaru;
            cout << "NIM Mahasiswa                 : ";
            getline(cin, nim);
            cout << "Tanggal Target Baru (YYYYMMDD): ";
            cin >> tanggalBaru;
            if (ubahTargetSidangLengkap(LM, root, nim, tanggalBaru)) {
                cout << "[BERHASIL] Target sidang diperbarui dan node BST diregenerasi." << endl;
            } else {
                cout << "[GAGAL] Mahasiswa tidak ditemukan atau tanggalBaru tidak valid (<= 0)." << endl;
            }
        } else if (pilihan == 11) {
            if (root == nullptr) {
                cout << "BST jadwal sidang masih kosong." << endl;
            } else {
                int sub;
                cout << "1. In-Order (Urut Tanggal Awal ke Akhir)" << endl;
                cout << "2. Pre-Order" << endl;
                cout << "3. Post-Order" << endl;
                cout << "4. Tampilkan Semua Traversal" << endl;
                cout << "Pilih sub-menu: ";
                cin >> sub;
                cout << endl;

                if (sub == 1) {
                    cout << "--- Traversal In-Order ---" << endl;
                    printInOrder(root);
                } else if (sub == 2) {
                    cout << "--- Traversal Pre-Order ---" << endl;
                    printPreOrder(root);
                } else if (sub == 3) {
                    cout << "--- Traversal Post-Order ---" << endl;
                    printPostOrder(root);
                } else if (sub == 4) {
                    cout << "--- Traversal In-Order ---" << endl;
                    printInOrder(root);
                    cout << "\n--- Traversal Pre-Order ---" << endl;
                    printPreOrder(root);
                    cout << "\n--- Traversal Post-Order ---" << endl;
                    printPostOrder(root);
                } else {
                    cout << "[PERINGATAN] Pilihan sub-menu tidak valid." << endl;
                }
            }
        } else if (pilihan == 12) {
            if (root == nullptr) {
                cout << "BST jadwal sidang masih kosong." << endl;
            } else {
                adrBST minNode = findMinBST(root);
                adrBST maxNode = findMaxBST(root);
                cout << "Jumlah Node BST : " << countNodeBST(root) << endl;
                cout << "Tinggi BST      : " << heightBST(root) << endl;
                if (minNode != nullptr && minNode->info != nullptr) {
                    cout << "Target Terawal  : ";
                    printFormatTanggal(minNode->info->info.tanggalTarget);
                    cout << " (" << minNode->info->info.nim << " - " << minNode->info->info.nama << ")" << endl;
                }
                if (maxNode != nullptr && maxNode->info != nullptr) {
                    cout << "Target Terjauh  : ";
                    printFormatTanggal(maxNode->info->info.tanggalTarget);
                    cout << " (" << maxNode->info->info.nim << " - " << maxNode->info->info.nama << ")" << endl;
                }
            }
        } else if (pilihan == 13) {
            string nip, nim;
            int peran;
            cout << "NIP Dosen              : ";
            getline(cin, nip);
            cout << "NIM Mahasiswa          : ";
            getline(cin, nim);
            cout << "Peran (1 = P1, 2 = P2) : ";
            cin >> peran;

            if (tetapkanPembimbing(LD, LM, nip, nim, peran)) {
                cout << "[BERHASIL] Dosen " << nip << " ditetapkan sebagai Pembimbing " << peran
                     << " untuk " << nim << "." << endl;
            } else {
                adrDosen D = searchDosen(LD, nip);
                adrMahasiswa M = searchMahasiswa(LM, nim);
                if (D == nullptr) {
                    cout << "[GAGAL] NIP dosen tidak ditemukan." << endl;
                } else if (M == nullptr) {
                    cout << "[GAGAL] NIM mahasiswa tidak ditemukan." << endl;
                } else if (peran != 1 && peran != 2) {
                    cout << "[GAGAL] Peran hanya boleh bernilai 1 atau 2." << endl;
                } else if (isConnected(LD, nip, nim)) {
                    cout << "[GAGAL] Dosen tersebut sudah membimbing mahasiswa ini." << endl;
                } else if (countMhsByDosen(D) >= D->info.kuotaBimbingan) {
                    cout << "[GAGAL] Kuota bimbingan dosen sudah penuh ("
                         << countMhsByDosen(D) << "/" << D->info.kuotaBimbingan << ")." << endl;
                } else if (countDosenByMhs(LD, nim) >= 2) {
                    cout << "[GAGAL] Mahasiswa sudah memiliki maksimal 2 dosen pembimbing." << endl;
                } else if (isPeranTerpakai(LD, nim, peran)) {
                    cout << "[GAGAL] Slot Pembimbing " << peran << " untuk mahasiswa ini sudah terisi." << endl;
                } else {
                    cout << "[GAGAL] Penetapan pembimbing ditolak." << endl;
                }
            }
        } else if (pilihan == 14) {
            int sub;
            cout << "1. Update Progres Mahasiswa (0-100%)" << endl;
            cout << "2. Tampilkan Mahasiswa Siap Sidang (100%)" << endl;
            cout << "Pilih sub-menu: ";
            cin >> sub;
            cin.ignore(1000, '\n');
            cout << endl;

            if (sub == 1) {
                string nim;
                int progresBaru;
                cout << "NIM Mahasiswa        : ";
                getline(cin, nim);
                cout << "Progres Baru (0-100) : ";
                cin >> progresBaru;
                if (updateProgresMahasiswa(LM, nim, progresBaru)) {
                    cout << "[BERHASIL] Progres mahasiswa " << nim << " diperbarui menjadi " << progresBaru << "%." << endl;
                } else {
                    cout << "[GAGAL] NIM tidak ditemukan atau nilai progres di luar rentang 0-100." << endl;
                }
            } else if (sub == 2) {
                cout << "--- Daftar Mahasiswa Siap Sidang (Progres 100%) ---" << endl;
                tampilkanMahasiswaSiapSidang(LM);
            } else {
                cout << "[PERINGATAN] Pilihan sub-menu tidak valid." << endl;
            }
        } else if (pilihan == 15) {
            int batasTanggal;
            bool ada = false;
            cout << "Masukkan batas tanggal sidang (YYYYMMDD): ";
            cin >> batasTanggal;
            cout << "\n--- Target Sidang Sebelum ";
            printFormatTanggal(batasTanggal);
            cout << " ---" << endl;
            tampilkanSidangSebelumTanggal(root, LD, batasTanggal, ada);
            if (!ada) {
                cout << "Tidak ada mahasiswa dengan target sidang sebelum tanggal tersebut." << endl;
            }
        } else if (pilihan == 16) {
            cout << "--- Dosen dengan Bimbingan Terbanyak ---" << endl;
            tampilkanDosenTerbanyak(LD);
            cout << "\n--- Dosen dengan Kuota Masih Tersedia ---" << endl;
            tampilkanDosenKuotaTersedia(LD);
        } else if (pilihan == 17) {
            int tanggalHariIni;
            bool ada = false;
            cout << "Masukkan tanggal hari ini (YYYYMMDD): ";
            cin >> tanggalHariIni;
            cout << "\n--- Mahasiswa Melewati Target Sidang per ";
            printFormatTanggal(tanggalHariIni);
            cout << " ---" << endl;
            tampilkanMahasiswaMelewatiTarget(root, LD, tanggalHariIni, ada);
            if (!ada) {
                cout << "Tidak ada mahasiswa yang melewati target sidang dengan progres < 100%." << endl;
            }
        } else if (pilihan == 18) {
            string kk;
            cout << "Masukkan Kelompok Keahlian (contoh: ICM, SIDE, TELE, RPL): ";
            getline(cin, kk);
            rekomendasiPembimbing(LD, kk);
        } else if (pilihan == 99) {
            loadDummyData(LD, LM, root);
            cout << "[BERHASIL] Data dummy dimuat (aman dipanggil ulang tanpa duplikasi)." << endl;
        } else if (pilihan == 0) {
            cout << "Program selesai. Terima kasih!" << endl;
        } else {
            cout << "[PERINGATAN] Pilihan menu tidak valid." << endl;
        }
    }

    return 0;
}