#include "MLL.h"

bool dokterTerdaftar(ListDokter L, adrDokter D) {
    adrDokter p = L.first;
    bool ketemu = false;
    while (p != nullptr && !ketemu) {
        if (p == D) {
            ketemu = true;
        } else {
            p = p->next;
        }
    }
    return ketemu;
}

bool pasienTerdaftar(adrDokter D, adrPasien P) {
    bool ketemu = false;
    if (D != nullptr) {
        adrPasien p = D->firstPasien;
        while (p != nullptr && !ketemu) {
            if (p == P) {
                ketemu = true;
            } else {
                p = p->next;
            }
        }
    }
    return ketemu;
}

void tampilkanInfoDokter(adrDokter D) {
    cout << "DOKTER   : " << D->info.namaDokter << "\n";
    cout << "ID       : " << D->info.idDokter << "\n";
    cout << "SPESIALIS: " << D->info.spesialis << "\n";
}

void tampilkanDaftarPasien(adrDokter D) {
    if (D == nullptr || D->firstPasien == nullptr) {
        cout << "  Belum ada pasien.\n";
    } else {
        adrPasien p = D->firstPasien;
        int nomor = 1;
        cout << "  DAFTAR PASIEN:\n";
        while (p != nullptr) {
            cout << "  " << nomor++ << ". " << p->info.namaPasien;
            cout << " [" << p->info.idPasien << "]\n";
            cout << "     Keluhan: " << p->info.keluhan << "\n";
            p = p->next;
        }
        cout << "  Total pasien: " << nomor - 1 << "\n";
    }
}

void createListDokter(ListDokter &L) {
    L.first = nullptr;
}

adrDokter alokasiDokter(infotypeDokter x) {
    adrDokter p = new elmDokter;
    p->info = x;
    p->next = nullptr;
    p->firstPasien = nullptr;
    return p;
}

void insertFirstDokter(ListDokter &L, adrDokter D) {
    if (D != nullptr && D->next == nullptr && !D->info.idDokter.empty()) {
        if (!dokterTerdaftar(L, D) && findDokter(L, D->info.idDokter) == nullptr) {
            D->next = L.first;
            L.first = D;
        }
    }
}

adrDokter findDokter(ListDokter L, string idDokter) {
    adrDokter p = L.first;
    adrDokter hasil = nullptr;
    while (p != nullptr && hasil == nullptr) {
        if (p->info.idDokter == idDokter) {
            hasil = p;
        } else {
            p = p->next;
        }
    }
    return hasil;
}

void deleteDokter(ListDokter &L, string idDokter) {
    adrDokter p = L.first;
    adrDokter prev = nullptr;
    while (p != nullptr && p->info.idDokter != idDokter) {
        prev = p;
        p = p->next;
    }
    if (p != nullptr) {
        adrPasien q = p->firstPasien;
        while (q != nullptr) {
            adrPasien temp = q;
            q = q->next;
            delete temp;
        }

        if (prev == nullptr) {
            L.first = p->next;
        } else {
            prev->next = p->next;
        }
        delete p;
    }
}

adrPasien alokasiPasien(infotypePasien x) {
    adrPasien p = new elmPasien;
    p->info = x;
    p->next = nullptr;
    return p;
}

void insertLastPasien(adrDokter D, adrPasien P) {
    if (D != nullptr && P != nullptr && P->next == nullptr && !P->info.idPasien.empty()) {
        if (!pasienTerdaftar(D, P) && findPasien(D, P->info.idPasien) == nullptr) {
            if (D->firstPasien == nullptr) {
                D->firstPasien = P;
            } else {
                adrPasien p = D->firstPasien;
                while (p->next != nullptr) {
                    p = p->next;
                }
                p->next = P;
            }
        }
    }
}

adrPasien findPasien(adrDokter D, string idPasien) {
    adrPasien hasil = nullptr;
    if (D != nullptr) {
        adrPasien p = D->firstPasien;
        while (p != nullptr && hasil == nullptr) {
            if (p->info.idPasien == idPasien) {
                hasil = p;
            } else {
                p = p->next;
            }
        }
    }
    return hasil;
}

void deletePasien(adrDokter D, string idPasien) {
    if (D != nullptr && D->firstPasien != nullptr) {
        adrPasien p = D->firstPasien;
        adrPasien prev = nullptr;
        while (p != nullptr && p->info.idPasien != idPasien) {
            prev = p;
            p = p->next;
        }
        if (p != nullptr) {
            if (prev == nullptr) {
                D->firstPasien = p->next;
            } else {
                prev->next = p->next;
            }
            delete p;
        }
    }
}

void showAllData(ListDokter L) {
    if (L.first == nullptr) {
        cout << "\nDATA DOKTER \n";
        cout << "Belum ada data dokter.\n";
    } else {
        cout << "\nDATA RUMAH SAKIT\n";
        adrDokter p = L.first;
        int totalDokter = 0;
        int totalPasien = 0;
        while (p != nullptr) {
            tampilkanInfoDokter(p);
            tampilkanDaftarPasien(p);
            totalPasien += countPasienByDokter(p);
            totalDokter++;
            p = p->next;
        }
        cout << "TOTAL DOKTER  : " << totalDokter << "\n";
        cout << "TOTAL PASIEN  : " << totalPasien << "\n";

    }
}

void showPasienByDokter(ListDokter L, string idDokter) {
    adrDokter D = findDokter(L, idDokter);
    if (D == nullptr) {
        cout << "\nDokter dengan ID " << idDokter << " tidak ditemukan.\n";
    } else {
        cout << "\nREKAM MEDIS PASIEN\n";
        tampilkanInfoDokter(D);
        tampilkanDaftarPasien(D);
    }
}

int countPasienByDokter(adrDokter D) {
    int count = 0;
    if (D != nullptr) {
        adrPasien p = D->firstPasien;
        while (p != nullptr) {
            count++;
            p = p->next;
        }
    }
    return count;
}

void showDokterTersibuk(ListDokter L) {
    if (L.first == nullptr) {
        cout << "\nBelum ada data dokter.\n";
    } else {
        int maxPasien = -1;
        adrDokter p = L.first;
        while (p != nullptr) {
            int jumlah = countPasienByDokter(p);
            if (jumlah > maxPasien) {
                maxPasien = jumlah;
            }
            p = p->next;
        }
        cout << "\nDOKTER TERSIBUK\n";
        p = L.first;
        while (p != nullptr) {
            if (countPasienByDokter(p) == maxPasien) {
                tampilkanInfoDokter(p);
                cout << "JUMLAH PASIEN: " << maxPasien << "\n";
            }
            p = p->next;
        }
    }
}

void pindahPasien(ListDokter &L, string idDokterAsal, string idDokterTujuan, string idPasien) {
    adrDokter asal = findDokter(L, idDokterAsal);
    adrDokter tujuan = findDokter(L, idDokterTujuan);

    if (asal == nullptr || tujuan == nullptr) {
        cout << "Gagal: dokter asal atau tujuan tidak ditemukan.\n";
    } else if (asal == tujuan) {
        cout << "Gagal: dokter asal dan tujuan sama.\n";
    } else {
        adrPasien P = findPasien(asal, idPasien);
        if (P == nullptr) {
            cout << "Gagal: pasien tidak ditemukan pada dokter asal.\n";
        } else if (findPasien(tujuan, idPasien) != nullptr) {
            cout << "Gagal: ID pasien sudah terdaftar pada dokter tujuan.\n";
        } else {
            adrPasien prev = nullptr;
            adrPasien q = asal->firstPasien;
            while (q != P) {
                prev = q;
                q = q->next;
            }

            if (prev == nullptr) {
                asal->firstPasien = P->next;
            } else {
                prev->next = P->next;
            }

            P->next = nullptr;
            insertLastPasien(tujuan, P);
            cout << "Pasien berhasil dipindahkan.\n";
        }
    }
}

void cariPasienGlobal(ListDokter L, string keyword) {
    if (L.first == nullptr) {
        cout << "\nBelum ada data dokter.\n";
    } else {
        adrDokter D = L.first;
        int ditemukan = 0;

        cout << "\nHASIL PENCARIAN PASIEN\n";

        while (D != nullptr) {
            adrPasien P = D->firstPasien;
            while (P != nullptr) {
                if (P->info.idPasien == keyword || P->info.namaPasien.find(keyword) != string::npos) {
                    cout << "\nID PASIEN   : " << P->info.idPasien;
                    cout << "\nNAMA        : " << P->info.namaPasien;
                    cout << "\nKELUHAN     : " << P->info.keluhan;
                    cout << "\nDOKTER      : " << D->info.namaDokter;
                    cout << "\nSPESIALIS   : " << D->info.spesialis << "\n";
                    ditemukan++;
                }
                P = P->next;
            }
            D = D->next;
        }

        if (ditemukan == 0) {
            cout << "Pasien tidak ditemukan.\n";
        } else {
            cout << "\nTotal hasil ditemukan: " << ditemukan << "\n";
        }
    }
}

void showDokterBySpesialis(ListDokter L, string spesialis) {
    if (L.first == nullptr) {
        cout << "\nBelum ada data dokter.\n";
    } else {
        adrDokter D = L.first;
        int ditemukan = 0;

        cout << "\nFILTER SPESIALISASI\n";
        cout << "Spesialisasi: " << spesialis << "\n";

        while (D != nullptr) {
            if (D->info.spesialis == spesialis) {
                tampilkanInfoDokter(D);
                cout << "JUMLAH PASIEN: " << countPasienByDokter(D) << "\n";
                ditemukan++;
            }
            D = D->next;
        }

        if (ditemukan == 0) {
            cout << "Tidak ada dokter dengan spesialisasi tersebut.\n";
        } else {
            cout << "\nTotal dokter ditemukan: " << ditemukan << "\n";
        }
    }
}

void showDashboard(ListDokter L) {
    if (L.first == nullptr) {
        cout << "Belum ada data rumah sakit.\n";
    } else {
        adrDokter D = L.first;
        int totalDokter = 0;
        int totalPasien = 0;
        int dokterKosong = 0;
        int maxSpesialis = 0;

        while (D != nullptr) {
            int jumlahPasien = countPasienByDokter(D);
            totalDokter++;
            totalPasien += jumlahPasien;
            if (jumlahPasien == 0) {
                dokterKosong++;
            }
            D = D->next;
        }

        D = L.first;
        while (D != nullptr) {
            int jumlahSpesialis = 0;
            adrDokter Q = L.first;
            while (Q != nullptr) {
                if (Q->info.spesialis == D->info.spesialis) {
                    jumlahSpesialis++;
                }
                Q = Q->next;
            }
            if (jumlahSpesialis > maxSpesialis) {
                maxSpesialis = jumlahSpesialis;
            }
            D = D->next;
        }

        cout << "\nDASHBOARD RUMAH SAKIT\n";
        cout << "Total dokter             : " << totalDokter << "\n";
        cout << "Total pasien             : " << totalPasien << "\n";
        cout << "Dokter tanpa pasien      : " << dokterKosong << "\n";
        cout << "Rata-rata pasien/dokter  : "
             << static_cast<double>(totalPasien) / totalDokter << "\n";

        cout << "\nSpesialisasi terbanyak (" << maxSpesialis << " dokter):\n";

        D = L.first;
        while (D != nullptr) {
            bool sudahDitampilkan = false;
            adrDokter Q = L.first;

            while (Q != D && !sudahDitampilkan) {
                if (Q->info.spesialis == D->info.spesialis) {
                    sudahDitampilkan = true;
                } else {
                    Q = Q->next;
                }
            }

            if (!sudahDitampilkan) {
                int jumlahSpesialis = 0;
                Q = L.first;
                while (Q != nullptr) {
                    if (Q->info.spesialis == D->info.spesialis) {
                        jumlahSpesialis++;
                    }
                    Q = Q->next;
                }

                if (jumlahSpesialis == maxSpesialis) {
                    cout << "- " << D->info.spesialis << " (" << jumlahSpesialis << " dokter)\n";
                }
            }
            D = D->next;
        }

        cout << "\n";
    }
}
