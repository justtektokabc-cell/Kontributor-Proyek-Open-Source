#include "mll.h"

void createListKontributor(ListKontributor &L) {
    // I.S. L sembarang
    // F.S. L terdefinisi sebagai list kontributor kosong (L.first = nullptr)
    L.first = nullptr;
}

void createListRepo(ListRepo &L) {
    // I.S. L sembarang
    // F.S. L terdefinisi sebagai list repository kosong (L.first = nullptr)
    L.first = nullptr;
}

adrKontributor alokasiKontributor(Kontributor x) {
    // I.S. Data kontributor x terdefinisi
    // F.S. Mengembalikan alamat elemen kontributor baru berisi x (next & firstRelasi = nullptr)
    adrKontributor P = new elmKontributor;
    P->info = x;
    P->firstRelasi = nullptr;
    P->next = nullptr;
    return P;
}

adrRepo alokasiRepo(Repository x) {
    // I.S. Data repository x terdefinisi
    // F.S. Mengembalikan alamat elemen repository baru berisi x (next = nullptr)
    adrRepo C = new elmRepo;
    C->info = x;
    C->next = nullptr;
    return C;
}

adrRelasi alokasiRelasi(adrRepo C, string peran, int commit) {
    // I.S. C terdefinisi (bukan nullptr), peran dan commit terdefinisi
    // F.S. Mengembalikan alamat elemen relasi baru yang menunjuk ke repository C
    adrRelasi R = new elmRelasi;
    R->repo = C;
    R->peran = peran;
    R->commit = commit;
    R->next = nullptr;
    return R;
}

void insertLastKontributor(ListKontributor &L, adrKontributor P) {
    // I.S. L terdefinisi (mungkin kosong), P sudah dialokasi
    // F.S. P ditambahkan sebagai elemen terakhir pada list kontributor L (Insert Last)
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrKontributor Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void insertFirstRepo(ListRepo &L, adrRepo C) {
    // I.S. L terdefinisi (mungkin kosong), C sudah dialokasi
    // F.S. C ditambahkan sebagai elemen pertama pada list repository L (Insert First)
    C->next = L.first;
    L.first = C;
}

void insertAfterRelasi(adrKontributor P, adrRelasi prec, adrRelasi R) {
    // I.S. P terdefinisi, R sudah dialokasi, prec elemen pada list relasi P atau nullptr
    // F.S. R disisipkan tepat setelah prec (atau menjadi elemen pertama jika prec = nullptr)
    if (prec == nullptr) {
        R->next = P->firstRelasi;
        P->firstRelasi = R;
    } else {
        R->next = prec->next;
        prec->next = R;
    }
}

void insertRelasi(adrKontributor P, adrRelasi R) {
    // I.S. P terdefinisi, R sudah dialokasi
    // F.S. R disisipkan ke list relasi P menggunakan insertAfterRelasi agar urut nama repo (A-Z)
    adrRelasi prec = nullptr;
    adrRelasi Q = P->firstRelasi;
    while (Q != nullptr && Q->repo->info.nama < R->repo->info.nama) {
        prec = Q;
        Q = Q->next;
    }
    insertAfterRelasi(P, prec, R);
}

adrKontributor findKontributor(ListKontributor L, string username) {
    // I.S. L terdefinisi, username terdefinisi
    // F.S. Mengembalikan alamat kontributor dengan username tsb, atau nullptr jika tidak ada
    adrKontributor P = L.first;
    while (P != nullptr && P->info.username != username) {
        P = P->next;
    }
    return P;
}

adrRepo findRepo(ListRepo L, string nama) {
    // I.S. L terdefinisi, nama repository terdefinisi
    // F.S. Mengembalikan alamat repository dengan nama tsb, atau nullptr jika tidak ada
    adrRepo C = L.first;
    while (C != nullptr && C->info.nama != nama) {
        C = C->next;
    }
    return C;
}

adrRelasi findRelasi(adrKontributor P, adrRepo C) {
    // I.S. P dan C terdefinisi (boleh nullptr)
    // F.S. Mengembalikan alamat relasi dari P ke C, atau nullptr jika keduanya tidak berelasi
    adrRelasi R = nullptr;
    if (P != nullptr) {
        R = P->firstRelasi;
        while (R != nullptr && R->repo != C) {
            R = R->next;
        }
    }
    return R;
}

bool isRelated(adrKontributor P, adrRepo C) {
    // I.S. P dan C terdefinisi (boleh nullptr)
    // F.S. Mengembalikan true jika P memiliki relasi ke C, dan false jika tidak
    return findRelasi(P, C) != nullptr;
}

void deleteRelasi(adrKontributor P, adrRepo C, adrRelasi &R) {
    // I.S. P dan C terdefinisi
    // F.S. Elemen relasi P ke C dilepas dari list relasi P dan disimpan di R (R = nullptr jika tidak ada)
    R = nullptr;
    if (P != nullptr && P->firstRelasi != nullptr) {
        if (P->firstRelasi->repo == C) {
            R = P->firstRelasi;
            P->firstRelasi = R->next;
            R->next = nullptr;
        } else {
            adrRelasi prec = P->firstRelasi;
            while (prec->next != nullptr && prec->next->repo != C) {
                prec = prec->next;
            }
            if (prec->next != nullptr) {
                R = prec->next;
                prec->next = R->next;
                R->next = nullptr;
            }
        }
    }
}

void deleteKontributor(ListKontributor &L, string username, adrKontributor &P) {
    // I.S. L dan username terdefinisi
    // F.S. Kontributor dengan username tsb dilepas dari L, seluruh relasinya didealokasi, P menyimpan alamatnya
    P = nullptr;
    if (L.first != nullptr) {
        if (L.first->info.username == username) {
            P = L.first;
            L.first = P->next;
        } else {
            adrKontributor prec = L.first;
            while (prec->next != nullptr && prec->next->info.username != username) {
                prec = prec->next;
            }
            if (prec->next != nullptr) {
                P = prec->next;
                prec->next = P->next;
            }
        }
    }
    if (P != nullptr) {
        P->next = nullptr;
        while (P->firstRelasi != nullptr) {
            adrRelasi R = P->firstRelasi;
            P->firstRelasi = R->next;
            delete R;
        }
    }
}

void deleteRepo(ListKontributor &LK, ListRepo &LR, string nama, adrRepo &C) {
    // I.S. LK, LR, dan nama repository terdefinisi
    // F.S. Seluruh relasi yang menunjuk ke repo tsb dihapus dari semua kontributor, repo dilepas dari LR ke C
    C = findRepo(LR, nama);
    if (C != nullptr) {
        adrKontributor P = LK.first;
        while (P != nullptr) {
            adrRelasi R;
            deleteRelasi(P, C, R);
            if (R != nullptr) {
                delete R;
            }
            P = P->next;
        }
        if (LR.first == C) {
            LR.first = C->next;
        } else {
            adrRepo prec = LR.first;
            while (prec->next != C) {
                prec = prec->next;
            }
            prec->next = C->next;
        }
        C->next = nullptr;
    }
}

void showKontributor(adrKontributor P) {
    // I.S. P terdefinisi (tidak nullptr)
    // F.S. Informasi atribut kontributor P ditampilkan ke layar
    cout << "@" << P->info.username << " | " << P->info.nama << " | favorit: " << P->info.bahasaFavorit << endl;
}

void showRepo(adrRepo C) {
    // I.S. C terdefinisi (tidak nullptr)
    // F.S. Informasi atribut repository C ditampilkan ke layar
    cout << C->info.nama << " | " << C->info.bahasaUtama << " | " << C->info.lisensi << " | star: " << C->info.star << endl;
}

void showAllKontributorDanRepo(ListKontributor L) {
    // I.S. L terdefinisi
    // F.S. Seluruh kontributor beserta daftar repository yang dikontribusinya tampil dalam bentuk tabel rapi
    adrKontributor P = L.first;
    if (P == nullptr) {
        cout << CLR_YELLOW << "(Belum ada kontributor terdaftar)" << CLR_RESET << endl;
    } else {
        string garis = "+---------------+--------------------+-----------+-----------------------------------+";
        cout << CLR_CYAN << garis << endl
             << "| " << CLR_BOLD << rataKiri("Username", 13) << CLR_RESET << CLR_CYAN
             << " | " << CLR_BOLD << rataKiri("Nama Lengkap", 18) << CLR_RESET << CLR_CYAN
             << " | " << CLR_BOLD << rataKiri("Favorit", 9) << CLR_RESET << CLR_CYAN
             << " | " << CLR_BOLD << rataKiri("Repository (Peran, Commit)", 33) << CLR_RESET << CLR_CYAN << " |" << endl
             << garis << CLR_RESET << endl;

        while (P != nullptr) {
            adrRelasi R = P->firstRelasi;
            if (R == nullptr) {
                cout << CLR_CYAN << "| " << CLR_YELLOW << rataKiri("@" + P->info.username, 13) << CLR_RESET
                     << CLR_CYAN << " | " << CLR_BOLD << rataKiri(P->info.nama, 18) << CLR_RESET
                     << CLR_CYAN << " | " << CLR_RESET << rataKiri(P->info.bahasaFavorit, 9)
                     << CLR_CYAN << " | " << CLR_RESET << rataKiri("(belum berkontribusi)", 33)
                     << CLR_CYAN << " |" << CLR_RESET << endl;
            } else {
                bool barisPertama = true;
                while (R != nullptr) {
                    string infoRepo = R->repo->info.nama + " (" + R->peran + ", " + to_string(R->commit) + " commit)";
                    if (barisPertama) {
                        cout << CLR_CYAN << "| " << CLR_YELLOW << rataKiri("@" + P->info.username, 13) << CLR_RESET
                             << CLR_CYAN << " | " << CLR_BOLD << rataKiri(P->info.nama, 18) << CLR_RESET
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri(P->info.bahasaFavorit, 9)
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri(infoRepo, 33)
                             << CLR_CYAN << " |" << CLR_RESET << endl;
                        barisPertama = false;
                    } else {
                        cout << CLR_CYAN << "| " << CLR_RESET << rataKiri("", 13)
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri("", 18)
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri("", 9)
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri(infoRepo, 33)
                             << CLR_CYAN << " |" << CLR_RESET << endl;
                    }
                    R = R->next;
                }
            }
            cout << CLR_CYAN << garis << CLR_RESET << endl;
            P = P->next;
        }
    }
}

void showAllRepoDanKontributor(ListKontributor LK, ListRepo LR) {
    // I.S. LK dan LR terdefinisi
    // F.S. Seluruh repository beserta seluruh kontributornya tampil utuh per baris dalam tabel rapi
    adrRepo C = LR.first;
    if (C == nullptr) {
        cout << CLR_YELLOW << "(Belum ada repository terdaftar)" << CLR_RESET << endl;
    } else {
        string garis = "+------------------+----------+-----------+-------+--------------------------------------+";
        cout << CLR_CYAN << garis << endl
             << "| " << CLR_BOLD << rataKiri("Nama Repository", 16) << CLR_RESET << CLR_CYAN
             << " | " << CLR_BOLD << rataKiri("Bahasa", 8) << CLR_RESET << CLR_CYAN
             << " | " << CLR_BOLD << rataKiri("Lisensi", 9) << CLR_RESET << CLR_CYAN
             << " | " << CLR_BOLD << rataKiri("Star", 5) << CLR_RESET << CLR_CYAN
             << " | " << CLR_BOLD << rataKiri("Kontributor (Peran, Commit)", 36) << CLR_RESET << CLR_CYAN << " |" << endl
             << garis << CLR_RESET << endl;

        while (C != nullptr) {
            adrKontributor P = LK.first;
            bool barisPertama = true;
            bool adaKontributor = false;

            while (P != nullptr) {
                adrRelasi R = findRelasi(P, C);
                if (R != nullptr) {
                    adaKontributor = true;
                    string infoKontrib = "@" + P->info.username + " (" + R->peran + ", " + to_string(R->commit) + " commit)";
                    if (barisPertama) {
                        cout << CLR_CYAN << "| " << CLR_BOLD << rataKiri(C->info.nama, 16) << CLR_RESET
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri(C->info.bahasaUtama, 8)
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri(C->info.lisensi, 9)
                             << CLR_CYAN << " | " << CLR_YELLOW << rataKiri(to_string(C->info.star), 5) << CLR_RESET
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri(infoKontrib, 36)
                             << CLR_CYAN << " |" << CLR_RESET << endl;
                        barisPertama = false;
                    } else {
                        cout << CLR_CYAN << "| " << CLR_RESET << rataKiri("", 16)
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri("", 8)
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri("", 9)
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri("", 5)
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri(infoKontrib, 36)
                             << CLR_CYAN << " |" << CLR_RESET << endl;
                    }
                }
                P = P->next;
            }

            if (!adaKontributor) {
                cout << CLR_CYAN << "| " << CLR_BOLD << rataKiri(C->info.nama, 16) << CLR_RESET
                     << CLR_CYAN << " | " << CLR_RESET << rataKiri(C->info.bahasaUtama, 8)
                     << CLR_CYAN << " | " << CLR_RESET << rataKiri(C->info.lisensi, 9)
                     << CLR_CYAN << " | " << CLR_YELLOW << rataKiri(to_string(C->info.star), 5) << CLR_RESET
                     << CLR_CYAN << " | " << CLR_RESET << rataKiri("(belum ada kontributor)", 36)
                     << CLR_CYAN << " |" << CLR_RESET << endl;
            }

            cout << CLR_CYAN << garis << CLR_RESET << endl;
            C = C->next;
        }
    }
}

int countRepoDariKontributor(adrKontributor P) {
    // I.S. P terdefinisi (boleh nullptr)
    // F.S. Mengembalikan jumlah repository (child) yang berelasi dengan kontributor P
    int n = 0;
    if (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            n++;
            R = R->next;
        }
    }
    return n;
}

int countKontributorDariRepo(ListKontributor LK, adrRepo C) {
    // I.S. LK dan C terdefinisi
    // F.S. Mengembalikan jumlah kontributor (parent) yang berelasi dengan repository C
    int n = 0;
    adrKontributor P = LK.first;
    while (P != nullptr) {
        if (isRelated(P, C)) {
            n++;
        }
        P = P->next;
    }
    return n;
}

string rataKiri(string teks, int lebar) {
    // I.S. teks dan lebar kolom terdefinisi
    // F.S. Mengembalikan string teks yang diratakan kiri sepanjang lebar karakter
    string hasil = teks;
    if ((int)hasil.length() > lebar && lebar > 3) {
        hasil = hasil.substr(0, lebar - 3) + "...";
    }
    while ((int)hasil.length() < lebar) {
        hasil = hasil + " ";
    }
    return hasil;
}
