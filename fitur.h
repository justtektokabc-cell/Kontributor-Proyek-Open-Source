#ifndef FITUR_H_INCLUDED
#define FITUR_H_INCLUDED

#include "mll.h"
#include "bst.h"

int countMaintainer(ListKontributor LK, adrRepo C);
void tampilMaintainer(ListKontributor LK, adrRepo C);
bool tambahRepoBaru(ListKontributor &LK, ListRepo &LR, adrNode &root, Repository data, string usernameMaintainer);
bool tambahRelasi(ListKontributor &LK, ListRepo LR, string username, string namaRepo, string peran);
bool hapusRepoLengkap(ListKontributor &LK, ListRepo &LR, adrNode &root, string namaRepo);
bool tambahStar(ListRepo LR, adrNode &root, string namaRepo, int tambahan);
bool catatCommit(ListKontributor LK, ListRepo LR, string username, string namaRepo, int jumlah);
void tampilTrending(adrNode root, ListKontributor LK, int n);
void tampilTrendingRek(adrNode root, ListKontributor LK, int n, int &counter);
bool hapusRelasiAman(ListKontributor &LK, ListRepo LR, string username, string namaRepo);
bool hapusKontributorAman(ListKontributor &LK, string username);
void rekomendasiRepo(ListKontributor LK, ListRepo LR, string username);
void kontributorPalingAktif(ListKontributor LK, string bahasa);
void repoBersama(ListKontributor LK, string username1, string username2);

#endif
