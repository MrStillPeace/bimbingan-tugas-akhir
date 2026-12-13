#include "MLL.h"

void createListDosen(ListDosen &LD){
    LD.first = nullptr;
}

void createListMahasiswa(ListMahasiswa &LM){

    LM.first = nullptr;
}

adrDosen alokasiDosen(DataDosen x){
    adrDosen P = new ElmDosen;
    P->info = x;
    P->relasi.first = nullptr;
    P->next = nullptr;
    return P;
}

adrMahasiswa alokasiMahasiswa(DataMahasiswa x){
    adrMahasiswa P = new ElmMahasiswa;
    P->info = x;
    P->next = nullptr;
    return P;
}

adrRelasi alokasiRelasi(adrMahasiswa targetMhs, int peran){
    adrRelasi R = new ElmRelasi;
    R->targetMhs = targetMhs;
    R->peran = peran;
    R->next = nullptr;
    return R;
}

void insertLastDosen(ListDosen &LD, adrDosen P){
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

    if (LM.first == nullptr) {
        LM.first = P;
    } else {
        P->next = LM.first;
        LM.first = P;
    }

}

void insertLastRelasi(adrDosen &D, adrRelasi R){
    if (D != nullptr && R != nullptr) {
        if (D->relasi.first == nullptr) {
            D->relasi.first = R;
        } else {
            adrRelasi last = D->relasi.first;
            while (last->next != nullptr) {
                last = last->next;
            }
            last->next = R;
        }
    }
};

adrDosen searchDosen(ListDosen LD, string nip){
    adrDosen P = LD.first;
    adrDosen found = nullptr;
    while (P != nullptr && found == nullptr) {
        if (P->info.nip == nip) {
            found = P;
        }
        P = P->next;
    }
    return found;
};


adrMahasiswa searchMahasiswa(ListMahasiswa LM, string nim){
    adrMahasiswa P = LM.first;
    adrMahasiswa found = nullptr;
    while (P != nullptr && found == nullptr) {
        if (P->info.nim == nim) {
            found = P;
        }
        P = P->next;
    }
    return found;
};


adrRelasi searchRelasi(adrDosen D, string nim){
    adrRelasi R = nullptr;
    adrRelasi found = nullptr;
    if (D != nullptr) {
        R = D->relasi.first;
        while (R != nullptr && found == nullptr) {
            if (R->targetMhs != nullptr && R->targetMhs->info.nim == nim) {
                found = R;
            }
            R = R->next;
        }
    }
    return found;
};


bool isConnected(ListDosen LD, string nip, string nim){
    adrDosen D = searchDosen(LD, nip);
    return ((searchRelasi(D, nim)) != nullptr);
};


bool isPeranTerpakai(ListDosen LD, string nim, int peran){
    adrDosen D = LD.first;
    bool terpakai = false;
    while (D != nullptr && !terpakai) {
        adrRelasi R = searchRelasi(D, nim);
        if (R != nullptr && R->peran == peran) {
            terpakai = true;
        }
        D = D->next;
    }
    return terpakai;
};


void deleteRelasi(adrDosen &D, string nim){
    if (D != nullptr && D->relasi.first != nullptr) {
        adrRelasi P = D->relasi.first;
        adrRelasi prev = nullptr;
        bool found = false;
        while (P != nullptr && !found) {
            if (P->targetMhs != nullptr && P->targetMhs->info.nim == nim) {
                if (prev == nullptr) {
                    D->relasi.first = P->next;
                } else {
                    prev->next = P->next;
                }
                P->next = nullptr;
                found = true;
            } else {
                prev = P;
                P = P->next;
            }
        }
    }
};


void deleteDosen(ListDosen &LD, string nip){
    adrDosen P = LD.first;
    adrDosen prev = nullptr;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.nip == nip) {
            adrRelasi R = P->relasi.first;
            adrRelasi nextR;
            while (R != nullptr) {
                nextR = R->next;
                R->targetMhs = nullptr;
                R->next = nullptr;
                R = nextR;
            }
            P->relasi.first = nullptr;

            if (prev == nullptr) {
                LD.first = P->next;
            } else {
                prev->next = P->next;
            }
            P->next = nullptr;
            found = true;
        } else {
            prev = P;
            P = P->next;
        }
    }
};

void deleteMahasiswa(ListDosen &LD, ListMahasiswa &LM, string nim){
    adrDosen D = LD.first;
    while (D != nullptr) {
        deleteRelasi(D, nim);
        D = D->next;
    }

    adrMahasiswa P = LM.first;
    adrMahasiswa prev = nullptr;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.nim == nim) {
            if (prev == nullptr) {
                LM.first = P->next;
            } else {
                prev->next = P->next;
            }
            P->next = nullptr;
            found = true;
        } else {
            prev = P;
            P = P->next;
        }
    }
};


void showAllDosenWithMhs(ListDosen LD){
    if (LD.first == nullptr) {
        cout << "Data dosen masih kosong." << endl;
    } else {
        adrDosen D = LD.first;
        while (D != nullptr) {
            cout << "NIP               : " << D->info.nip << endl;
            cout << "Nama Dosen        : " << D->info.nama << endl;
            cout << "Kelompok Keahlian : " << D->info.kelompokKeahlian << endl;
            cout << "Kuota Bimbingan   : " << D->info.kuotaBimbingan << endl;
            cout << "Daftar Mahasiswa Bimbingan:" << endl;

            adrRelasi R = D->relasi.first;
            if (R == nullptr) {
                cout << "  - Belum ada mahasiswa bimbingan." << endl;
            } else {
                while (R != nullptr) {
                    if (R->targetMhs != nullptr) {
                        cout << "  - [" << R->targetMhs->info.nim << "] "
                             << R->targetMhs->info.nama
                             << " | Judul TA: " << R->targetMhs->info.judulTA
                             << " | Progres: " << R->targetMhs->info.progres << "%"
                             << " | Peran: Pembimbing " << R->peran << endl;
                    }
                    R = R->next;
                }
            }
            cout << "----------------------------------------" << endl;
            D = D->next;
        }
    }
};


void showAllMhsWithDosen(ListDosen LD, ListMahasiswa LM){
    if (LM.first == nullptr) {
        cout << "Data mahasiswa masih kosong." << endl;
    } else {
        adrMahasiswa M = LM.first;
        while (M != nullptr) {
            cout << "NIM            : " << M->info.nim << endl;
            cout << "Nama Mahasiswa : " << M->info.nama << endl;
            cout << "Judul TA       : " << M->info.judulTA << endl;
            cout << "Progres        : " << M->info.progres << "%" << endl;
            cout << "Tanggal Target : " << M->info.tanggalTarget << endl;

            string pembimbing1 = "-";
            string pembimbing2 = "-";
            adrDosen D = LD.first;
            while (D != nullptr) {
                adrRelasi R = searchRelasi(D, M->info.nim);
                if (R != nullptr) {
                    if (R->peran == 1) {
                        pembimbing1 = D->info.nama + " (" + D->info.nip + ")";
                    } else if (R->peran == 2) {
                        pembimbing2 = D->info.nama + " (" + D->info.nip + ")";
                    }
                }
                D = D->next;
            }

            cout << "Pembimbing 1   : " << pembimbing1 << endl;
            cout << "Pembimbing 2   : " << pembimbing2 << endl;
            cout << "----------------------------------------" << endl;
            M = M->next;
        }
    }
};


void showPembimbingByMhs(ListDosen LD, string nim){
    string pembimbing1 = "-";
    string pembimbing2 = "-";
    adrDosen D = LD.first;

    while (D != nullptr) {
        adrRelasi R = searchRelasi(D, nim);
        if (R != nullptr) {
            if (R->peran == 1) {
                pembimbing1 = D->info.nama + " (" + D->info.nip + ")";
            } else if (R->peran == 2) {
                pembimbing2 = D->info.nama + " (" + D->info.nip + ")";
            }
        }
        D = D->next;
    }

    cout << "Data Pembimbing Mahasiswa NIM " << nim << ":" << endl;
    cout << "Pembimbing 1 : " << pembimbing1 << endl;
    cout << "Pembimbing 2 : " << pembimbing2 << endl;
};


int countMhsByDosen(adrDosen D){
    int count = 0;
    if (D != nullptr) {
        adrRelasi R = D->relasi.first;
        while (R != nullptr) {
            count++;
            R = R->next;
        }
    }
    return count;
};


int countDosenByMhs(ListDosen LD, string nim){
    int count = 0;
    adrDosen D = LD.first;
    while (D != nullptr) {
        if (searchRelasi(D, nim) != nullptr) {
            count++;
        }
        D = D->next;
    }
    return count;
};