#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Repository {
    string nama;
    string bahasaUtama;
    string lisensi;
    int star;
};

typedef struct elmRepo *adrRepo;
struct elmRepo {
    Repository info;
    adrRepo next;
};

typedef struct elmRelasi *adrRelasi;
struct elmRelasi {
    adrRepo repo;
    string peran;
    int commit;
    adrRelasi next;
};

struct Kontributor {
    string username;
    string nama;
    string bahasaFavorit;
};

typedef struct elmKontributor *adrKontributor;
struct elmKontributor {
    Kontributor info;
    adrRelasi firstRelasi;
    adrKontributor next;
};

struct ListKontributor {
    adrKontributor first;
};

struct ListRepo {
    adrRepo first;
};

void createListKontributor(ListKontributor &L);
void createListRepo(ListRepo &L);
adrKontributor alokasiKontributor(Kontributor x);
adrRepo alokasiRepo(Repository x);
adrRelasi alokasiRelasi(adrRepo C, string peran, int commit);
void insertLastKontributor(ListKontributor &L, adrKontributor P);
void insertFirstRepo(ListRepo &L, adrRepo C);
void insertAfterRelasi(adrKontributor P, adrRelasi prec, adrRelasi R);
void insertRelasi(adrKontributor P, adrRelasi R);
adrKontributor findKontributor(ListKontributor L, string username);
adrRepo findRepo(ListRepo L, string nama);
adrRelasi findRelasi(adrKontributor P, adrRepo C);
bool isRelated(adrKontributor P, adrRepo C);
void deleteRelasi(adrKontributor P, adrRepo C, adrRelasi &R);
void deleteKontributor(ListKontributor &L, string username, adrKontributor &P);
void deleteRepo(ListKontributor &LK, ListRepo &LR, string nama, adrRepo &C);
void showKontributor(adrKontributor P);
void showRepo(adrRepo C);
void showAllKontributorDanRepo(ListKontributor L);
void showAllRepoDanKontributor(ListKontributor LK, ListRepo LR);
int countRepoDariKontributor(adrKontributor P);
int countKontributorDariRepo(ListKontributor LK, adrRepo C);

const string CLR_RESET  = "\033[0m";
const string CLR_BOLD   = "\033[1m";
const string CLR_CYAN   = "\033[36m";
const string CLR_GREEN  = "\033[32m";
const string CLR_YELLOW = "\033[33m";
const string CLR_RED    = "\033[31m";
string rataKiri(string teks, int lebar);
#endif
