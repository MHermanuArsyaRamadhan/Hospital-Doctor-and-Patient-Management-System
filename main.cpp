#include "MLL.h"

string formatID(string prefix, int nomor) {
    if (nomor < 10) {
        return prefix + "0" + to_string(nomor);
    } else {
        return prefix + to_string(nomor);
    }
}

bool idPasienSudahAda(ListDokter L, string idPasien) {
    adrDokter d = L.first;
    bool ada = false;
    while (d != nullptr && !ada) {
        if (findPasien(d, idPasien) != nullptr) {
            ada = true;
        } else {
            d = d->next;
        }
    }
    return ada;
}

string buatIdDokterOtomatis(ListDokter L) {
    int nomor = 1;
    string kandidat = formatID("D", nomor);
    while (findDokter(L, kandidat) != nullptr) {
        nomor++;
        kandidat = formatID("D", nomor);
    }
    return kandidat;
}

string buatIdPasienOtomatis(ListDokter L) {
    int nomor = 1;
    string kandidat = formatID("P", nomor);
    while (idPasienSudahAda(L, kandidat)) {
        nomor++;
        kandidat = formatID("P", nomor);
    }
    return kandidat;
}

adrDokter pilihDokter(ListDokter L, string judul) {
    adrDokter hasil = nullptr;
    if (L.first == nullptr) {
        cout << "(Belum ada data dokter)\n";
    } else {
        cout << "Daftar Dokter:\n";
        adrDokter p = L.first;
        int total = 0;
        while (p != nullptr) {
            total++;
            cout << "  " << total << ". [" << p->info.idDokter << "] "
                 << p->info.namaDokter << " (" << p->info.spesialis << ")\n";
            p = p->next;
        }

        int nomor;
        cout << judul << "(1-" << total << ", 0 batal):";
        cin >> nomor;
        cin.ignore();

        if (nomor == 0) {
            cout << "Dibatalkan.\n";
        } else if (nomor < 1 || nomor > total) {
            cout << "Nomor dokter tidak valid.\n";
        } else {
            p = L.first;
            int idx = 1;
            while (p != nullptr && idx < nomor) {
                p = p->next;
                idx++;
            }
            hasil = p;
        }
    }
    return hasil;
}

adrPasien pilihPasien(adrDokter D, string judul) {
    adrPasien hasil = nullptr;
    if (D == nullptr || D->firstPasien == nullptr) {
        cout << "  (Belum ada pasien pada dokter ini)\n";
    } else {
        cout << "  Daftar Pasien (" << D->info.namaDokter << "):\n";
        adrPasien p = D->firstPasien;
        int total = 0;
        while (p != nullptr) {
            total++;
            cout << "  " << total << ". [" << p->info.idPasien << "] "
                 << p->info.namaPasien << " - " << p->info.keluhan << "\n";
            p = p->next;
        }

        int nomor;
        cout << judul << " (1-" << total << ", 0 batal): ";
        cin >> nomor;
        cin.ignore();

        if (nomor == 0) {
            cout << "Dibatalkan.\n";
        } else if (nomor < 1 || nomor > total) {
            cout << "Nomor pasien tidak valid.\n";
        } else {
            p = D->firstPasien;
            int idx = 1;
            while (p != nullptr && idx < nomor) {
                p = p->next;
                idx++;
            }
            hasil = p;
        }
    }
    return hasil;
}

void tampilkanDaftarSpesialis(ListDokter L) {
    if (L.first != nullptr) {
        cout << "  Spesialis tersedia: ";
        adrDokter d = L.first;
        bool pertama = true;
        while (d != nullptr) {
            bool sudahAda = false;
            adrDokter q = L.first;
            while (q != d && !sudahAda) {
                if (q->info.spesialis == d->info.spesialis) {
                    sudahAda = true;
                } else {
                    q = q->next;
                }
            }
            if (!sudahAda) {
                if (!pertama) {
                    cout << ", ";
                }
                cout << d->info.spesialis;
                pertama = false;
            }
            d = d->next;
        }
        cout << "\n";
    }
}

void muatContohData(ListDokter &L) {
    insertFirstDokter(L, alokasiDokter({"D01", "dr. Budi", "Umum"}));
    insertFirstDokter(L, alokasiDokter({"D02", "dr. Clara, Sp.A", "Anak"}));
    insertFirstDokter(L, alokasiDokter({"D03", "dr. Hendra, Sp.JP", "Jantung"}));

    adrDokter d1 = findDokter(L, "D01");
    adrDokter d2 = findDokter(L, "D02");
    adrDokter d3 = findDokter(L, "D03");

    if (!idPasienSudahAda(L, "P01")) insertLastPasien(d1, alokasiPasien({"P01", "Andi", "Demam"}));
    if (!idPasienSudahAda(L, "P02")) insertLastPasien(d1, alokasiPasien({"P02", "Siti", "Batuk"}));
    if (!idPasienSudahAda(L, "P03")) insertLastPasien(d2, alokasiPasien({"P03", "Raka", "Flu ringan"}));
    if (!idPasienSudahAda(L, "P04")) insertLastPasien(d3, alokasiPasien({"P04", "Bima", "Nyeri dada"}));
}

void tampilkanMenu() {
    cout << "\n\n";
    cout << "HOSPITAL DOCTOR & PATIENT SYSTEM\n\n";
    cout << " 1.  Tambah Data Dokter\n";
    cout << " 2.  Tambah Data Pasien ke Dokter\n";
    cout << " 3.  Tampilkan Semua Data Dokter & Pasien\n";
    cout << " 4.  Tampilkan Pasien Berdasarkan Dokter\n";
    cout << " 5.  Hitung Jumlah Pasien per Dokter\n";
    cout << " 6.  Tampilkan Dokter Tersibuk\n";
    cout << " 7.  Pindahkan Pasien ke Dokter Lain\n";
    cout << " 8.  Hapus Data Pasien\n";
    cout << " 9.  Hapus Data Dokter\n";
    cout << " 10. Cari Pasien secara Global\n";
    cout << " 11. Filter Dokter berdasarkan Spesialis\n";
    cout << " 12. Dashboard Statistik Rumah Sakit\n";
    cout << " 13. Balik Data Awal\n";
    cout << " 0.  Keluar\n\n"; //
}

int main() {
    ListDokter L;
    createListDokter(L);

    muatContohData(L);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanMenu();
        cout << " Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            cout << "\nTAMBAH DOKTER (Kosongkan Nama untuk batal) \n";
            infotypeDokter d;
            d.idDokter = buatIdDokterOtomatis(L);
            cout << "ID Dokter (otomatis) : " << d.idDokter << "\n";

            cout << "Nama Dokter (cth: dr. Rina, Sp.M) : ";
            getline(cin, d.namaDokter);

            if (d.namaDokter == "") {
                cout << "Dibatalkan.\n";
            } else {
                cout << "Spesialis   (cth: Mata)           : ";
                getline(cin, d.spesialis);
                if (d.spesialis == "") {
                    cout << "Gagal: spesialis tidak boleh kosong.\n";
                } else {
                    insertFirstDokter(L, alokasiDokter(d));
                    cout << "Dokter [" << d.idDokter << "] berhasil ditambahkan.\n";
                }
            }
        } else if (pilihan == 2) {
            cout << "\nTAMBAH PASIEN KE DOKTER \n";
            adrDokter D = pilihDokter(L, "Pilih dokter tujuan");

            if (D != nullptr) {
                infotypePasien p;
                p.idPasien = buatIdPasienOtomatis(L);
                cout << "ID Pasien (otomatis) : " << p.idPasien << "\n";

                cout << "Nama Pasien (kosong = batal) : ";
                getline(cin, p.namaPasien);

                if (p.namaPasien == "") {
                    cout << "Dibatalkan.\n";
                } else {
                    cout << "Keluhan (cth: Sakit kepala)  : ";
                    getline(cin, p.keluhan);
                    if (p.keluhan == "") {
                        cout << "Gagal: keluhan tidak boleh kosong.\n";
                    } else {
                        insertLastPasien(D, alokasiPasien(p));
                        cout << "Pasien [" << p.idPasien << "] berhasil ditambahkan ke "
                             << D->info.namaDokter << ".\n";
                    }
                }
            }
        } else if (pilihan == 3) {
            showAllData(L);
        } else if (pilihan == 4) {
            cout << "\nLIHAT PASIEN PER DOKTER \n";
            adrDokter D = pilihDokter(L, "Pilih dokter");
            if (D != nullptr) {
                showPasienByDokter(L, D->info.idDokter);
            }
        } else if (pilihan == 5) {
            cout << "\nHITUNG PASIEN PER DOKTER \n";
            adrDokter D = pilihDokter(L, "Pilih dokter");
            if (D != nullptr) {
                cout << "Jumlah pasien " << D->info.namaDokter
                     << " [" << D->info.idDokter << "] : "
                     << countPasienByDokter(D) << "\n";
            }
        } else if (pilihan == 6) {
            showDokterTersibuk(L);
        } else if (pilihan == 7) {
            cout << "\nPINDAHKAN PASIEN \n";
            adrDokter DAsal = pilihDokter(L, "Pilih dokter asal");
            if (DAsal != nullptr) {
                adrPasien P = pilihPasien(DAsal, "Pilih pasien yang dipindah");
                if (P != nullptr) {
                    adrDokter DTujuan = pilihDokter(L, "Pilih dokter tujuan");
                    if (DTujuan != nullptr) {
                        pindahPasien(L, DAsal->info.idDokter, DTujuan->info.idDokter, P->info.idPasien);
                    }
                }
            }
        } else if (pilihan == 8) {
            cout << "\nHAPUS PASIEN \n";
            adrDokter D = pilihDokter(L, "Pilih dokter");
            if (D != nullptr) {
                adrPasien P = pilihPasien(D, "Pilih pasien yang dihapus");
                if (P != nullptr) {
                    string idHapus = P->info.idPasien;
                    deletePasien(D, idHapus);
                    cout << "Pasien [" << idHapus << "] berhasil dihapus.\n";
                }
            }
        } else if (pilihan == 9) {
            cout << "\nHAPUS DOKTER \n";
            adrDokter D = pilihDokter(L, "Pilih dokter yang dihapus");
            if (D != nullptr) {
                string idHapus = D->info.idDokter;
                deleteDokter(L, idHapus);
                cout << "Dokter [" << idHapus << "] beserta pasiennya berhasil dihapus.\n";
            }
        } else if (pilihan == 10) {
            string keyword;
            cout << "Masukkan ID atau nama pasien (cth: P01 atau Andi) : ";
            getline(cin, keyword);
            if (keyword == "") {
                cout << "Kata kunci tidak boleh kosong.\n";
            } else {
                cariPasienGlobal(L, keyword);
            }
        } else if (pilihan == 11) {
            cout << "\nFILTER DOKTER BERDASARKAN SPESIALIS \n";
            tampilkanDaftarSpesialis(L);
            string spesialis;
            cout << "Masukkan spesialisasi dokter (cth: Umum) : ";
            getline(cin, spesialis);
            if (spesialis == "") {
                cout << "Spesialisasi tidak boleh kosong.\n";
            } else {
                showDokterBySpesialis(L, spesialis);
            }
        } else if (pilihan == 12) {
            showDashboard(L);
        } else if (pilihan == 13) {
            muatContohData(L);
            cout << "Contoh data (D01-D03) berhasil dimuat.\n";
        } else if (pilihan == 0) {
            cout << "Program selesai.\n";
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }

    return 0;
}
