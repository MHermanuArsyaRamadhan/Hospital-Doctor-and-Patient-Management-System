#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>
using namespace std;

struct infotypeDokter {
    string idDokter;
    string namaDokter;
    string spesialis;
};

struct infotypePasien {
    string idPasien;
    string namaPasien;
    string keluhan;
};

typedef struct elmDokter *adrDokter;
typedef struct elmPasien *adrPasien;

struct elmPasien {
    infotypePasien info;
    adrPasien next;
};

struct elmDokter {
    infotypeDokter info;
    adrDokter next;
    adrPasien firstPasien;
};

struct ListDokter {
    adrDokter first;
};

void createListDokter(ListDokter &L);
adrDokter alokasiDokter(infotypeDokter x);
void insertFirstDokter(ListDokter &L, adrDokter D);
adrDokter findDokter(ListDokter L, string idDokter);
void deleteDokter(ListDokter &L, string idDokter);
adrPasien alokasiPasien(infotypePasien x);
void insertLastPasien(adrDokter D, adrPasien P);
adrPasien findPasien(adrDokter D, string idPasien);
void deletePasien(adrDokter D, string idPasien);
void showAllData(ListDokter L);
void showPasienByDokter(ListDokter L, string idDokter);
int countPasienByDokter(adrDokter D);
void showDokterTersibuk(ListDokter L);
void pindahPasien(ListDokter &L, string idDokterAsal, string idDokterTujuan, string idPasien);
void cariPasienGlobal(ListDokter L, string pasien);
void showDokterBySpesialis(ListDokter L, string spesialis);
void showDashboard(ListDokter L);

#endif
