#include "fitur.h"

int countMaintainer(ListKontributor LK, adrRepo C) {
    // I.S. LK dan C terdefinisi (C tidak nullptr)
    // F.S. Mengembalikan jumlah kontributor yang memiliki peran "maintainer" pada repository C
    int n = 0;
    adrKontributor P = LK.first;
    while (P != nullptr) {
        adrRelasi R = findRelasi(P, C);
        if (R != nullptr && R->peran == "maintainer") {
            n++;
        }
        P = P->next;
    }
    return n;
}

bool tambahRepoBaru(ListKontributor &LK, ListRepo &LR, adrNode &root, Repository data, string usernameMaintainer) {
    // I.S. LK, LR, root, data repository, dan usernameMaintainer terdefinisi
    // F.S. Jika usernameMaintainer ditemukan, nama repo belum ada, dan star >= 0: repo masuk ke LR, relasi pertama otomatis dibuat sebagai "maintainer", node masuk ke BST, return true
    bool ok = false;
    adrKontributor P = findKontributor(LK, usernameMaintainer);
    if (P != nullptr && findRepo(LR, data.nama) == nullptr && data.star >= 0) {
        adrRepo C = alokasiRepo(data);
        insertFirstRepo(LR, C);
        insertRelasi(P, alokasiRelasi(C, "maintainer", 0));
        insertNode(root, alokasiNode(C));
        ok = true;
    }
    return ok;
}

bool tambahRelasi(ListKontributor &LK, ListRepo LR, string username, string namaRepo, string peran) {
    // I.S. LK, LR, username, namaRepo, dan peran terdefinisi
    // F.S. Jika kontributor & repo ada, belum berelasi, dan peran valid: relasi baru (commit = 0) ditambahkan ke list relasi kontributor tsb, return true
    bool ok = false;
    adrKontributor P = findKontributor(LK, username);
    adrRepo C = findRepo(LR, namaRepo);
    if (P != nullptr && C != nullptr && !isRelated(P, C) &&
        (peran == "maintainer" || peran == "contributor")) {
        insertRelasi(P, alokasiRelasi(C, peran, 0));
        ok = true;
    }
    return ok;
}

bool hapusRepoLengkap(ListKontributor &LK, ListRepo &LR, adrNode &root, string namaRepo) {
    // I.S. LK, LR, root, dan namaRepo terdefinisi
    // F.S. Jika repo ada: seluruh relasi pada MLL dihapus, node dihapus dari BST, elemen repo didealokasi dari memori, dan mengembalikan true
    bool ok = false;
    adrRepo C;
    deleteRepo(LK, LR, namaRepo, C);
    if (C != nullptr) {
        bool terhapus;
        deleteNode(root, C->info.star, C->info.nama, terhapus);
        delete C;
        ok = true;
    }
    return ok;
}

bool tambahStar(ListRepo LR, adrNode &root, string namaRepo, int tambahan) {
    // I.S. LR, root, namaRepo, dan nilai tambahan star terdefinisi
    // F.S. Jika repo ditemukan dan tambahan > 0: node lama dihapus dari BST, nilai star ditambah, lalu node dimasukkan ulang ke BST; mengembalikan true
    bool ok = false;
    adrRepo C = findRepo(LR, namaRepo);
    if (C != nullptr && tambahan > 0) {
        bool terhapus;
        deleteNode(root, C->info.star, C->info.nama, terhapus);
        C->info.star = C->info.star + tambahan;
        insertNode(root, alokasiNode(C));
        ok = true;
    }
    return ok;
}

bool catatCommit(ListKontributor LK, ListRepo LR, string username, string namaRepo, int jumlah) {
    // I.S. LK, LR, username, namaRepo, dan jumlah commit terdefinisi
    // F.S. Jika kontributor & repo berelasi serta jumlah > 0: nilai commit pada relasi bertambah tanpa mengubah struktur BST; mengembalikan true
    bool ok = false;
    adrRelasi R = findRelasi(findKontributor(LK, username), findRepo(LR, namaRepo));
    if (R != nullptr && jumlah > 0) {
        R->commit = R->commit + jumlah;
        ok = true;
    }
    return ok;
}

void tampilTrendingRek(adrNode root, ListKontributor LK, int n, int &counter) {
    // I.S. root, LK, batas n, dan counter jumlah repo tertampil terdefinisi
    // F.S. Menelusuri BST secara reverse in-order (kanan-akar-kiri) dan mencetak baris tabel trending
    if (root != nullptr && counter < n) {
        tampilTrendingRek(root->right, LK, n, counter);
        if (counter < n) {
            counter++;
            string garis = "+------+------------------+----------+-------+------------------------+";
            adrKontributor P = LK.first;
            bool barisPertama = true;
            bool adaMaintainer = false;

            while (P != nullptr) {
                adrRelasi R = findRelasi(P, root->repo);
                if (R != nullptr && R->peran == "maintainer") {
                    adaMaintainer = true;
                    if (barisPertama) {
                        cout << CLR_CYAN << "| " << CLR_BOLD << rataKiri("#" + to_string(counter), 4) << CLR_RESET
                             << CLR_CYAN << " | " << CLR_BOLD << rataKiri(root->repo->info.nama, 16) << CLR_RESET
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri(root->repo->info.bahasaUtama, 8)
                             << CLR_CYAN << " | " << CLR_YELLOW << rataKiri(to_string(root->repo->info.star), 5) << CLR_RESET
                             << CLR_CYAN << " | " << CLR_GREEN << rataKiri("@" + P->info.username, 22) << CLR_RESET
                             << CLR_CYAN << " |" << CLR_RESET << endl;
                        barisPertama = false;
                    } else {
                        cout << CLR_CYAN << "| " << CLR_RESET << rataKiri("", 4)
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri("", 16)
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri("", 8)
                             << CLR_CYAN << " | " << CLR_RESET << rataKiri("", 5)
                             << CLR_CYAN << " | " << CLR_GREEN << rataKiri("@" + P->info.username, 22) << CLR_RESET
                             << CLR_CYAN << " |" << CLR_RESET << endl;
                    }
                }
                P = P->next;
            }

            if (!adaMaintainer) {
                cout << CLR_CYAN << "| " << CLR_BOLD << rataKiri("#" + to_string(counter), 4) << CLR_RESET
                     << CLR_CYAN << " | " << CLR_BOLD << rataKiri(root->repo->info.nama, 16) << CLR_RESET
                     << CLR_CYAN << " | " << CLR_RESET << rataKiri(root->repo->info.bahasaUtama, 8)
                     << CLR_CYAN << " | " << CLR_YELLOW << rataKiri(to_string(root->repo->info.star), 5) << CLR_RESET
                     << CLR_CYAN << " | " << CLR_RESET << rataKiri("-", 22)
                     << CLR_CYAN << " |" << CLR_RESET << endl;
            }
            cout << CLR_CYAN << garis << CLR_RESET << endl;
        }
        tampilTrendingRek(root->left, LK, n, counter);
    }
}

void tampilTrending(adrNode root, ListKontributor LK, int n) {
    // I.S. root, LK, dan batas jumlah tampilan n terdefinisi
    // F.S. Menampilkan maksimal n repository dengan star tertinggi dalam bentuk tabel rapi
    int counter = 0;
    if (root == nullptr) {
        cout << CLR_YELLOW << "(Belum ada repository terdaftar)" << CLR_RESET << endl;
    } else if (n <= 0) {
        cout << CLR_RED << "(Jumlah peringkat harus lebih dari 0)" << CLR_RESET << endl;
    } else {
        string garis = "+------+------------------+----------+-------+------------------------+";
        cout << CLR_CYAN << garis << endl
             << "| " << CLR_BOLD << rataKiri("Rank", 4) << CLR_RESET << CLR_CYAN
             << " | " << CLR_BOLD << rataKiri("Nama Repository", 16) << CLR_RESET << CLR_CYAN
             << " | " << CLR_BOLD << rataKiri("Bahasa", 8) << CLR_RESET << CLR_CYAN
             << " | " << CLR_BOLD << rataKiri("Star", 5) << CLR_RESET << CLR_CYAN
             << " | " << CLR_BOLD << rataKiri("Maintainer", 22) << CLR_RESET << CLR_CYAN << " |" << endl
             << garis << CLR_RESET << endl;
        tampilTrendingRek(root, LK, n, counter);
    }
}

bool hapusRelasiAman(ListKontributor &LK, ListRepo LR, string username, string namaRepo) {
    // I.S. LK, LR, username, dan namaRepo terdefinisi
    // F.S. Menghapus relasi kontributor-repo kecuali jika ia adalah maintainer terakhir repo tsb; mengembalikan true jika relasi berhasil dihapus
    bool ok = false;
    adrKontributor P = findKontributor(LK, username);
    adrRepo C = findRepo(LR, namaRepo);
    adrRelasi R = findRelasi(P, C);
    if (R != nullptr) {
        if (R->peran == "maintainer" && countMaintainer(LK, C) <= 1) {
            cout << "Ditolak: @" << username << " adalah maintainer terakhir " << namaRepo << "." << endl;
        } else {
            deleteRelasi(P, C, R);
            delete R;
            ok = true;
        }
    }
    return ok;
}

bool hapusKontributorAman(ListKontributor &LK, string username) {
    // I.S. LK dan username terdefinisi
    // F.S. Menghapus kontributor beserta seluruh relasinya kecuali jika ia menjadi maintainer terakhir pada minimal satu repository; mengembalikan true jika berhasil dihapus
    bool ok = false;
    adrKontributor P = findKontributor(LK, username);
    if (P != nullptr) {
        bool aman = true;
        adrRelasi R = P->firstRelasi;
        while (R != nullptr && aman) {
            if (R->peran == "maintainer" && countMaintainer(LK, R->repo) <= 1) {
                aman = false;
                cout << "Ditolak: @" << username << " adalah maintainer terakhir " << R->repo->info.nama << "." << endl;
            }
            R = R->next;
        }
        if (aman) {
            deleteKontributor(LK, username, P);
            delete P;
            ok = true;
        }
    }
    return ok;
}

void rekomendasiRepo(ListKontributor LK, ListRepo LR, string username) {
    // I.S. LK, LR, dan username terdefinisi
    // F.S. Menampilkan daftar repository dengan bahasaUtama sama dengan bahasaFavorit kontributor yang belum pernah ia kontribusi
    adrKontributor P = findKontributor(LK, username);
    if (P == nullptr) {
        cout << "Kontributor tidak ditemukan." << endl;
    } else {
        int n = 0;
        cout << "Rekomendasi " << P->info.bahasaFavorit << " untuk @" << username << ":" << endl;
        adrRepo C = LR.first;
        while (C != nullptr) {
            if (C->info.bahasaUtama == P->info.bahasaFavorit && !isRelated(P, C)) {
                cout << "  - ";
                showRepo(C);
                n++;
            }
            C = C->next;
        }
        if (n == 0) {
            cout << "  (tidak ada rekomendasi)" << endl;
        }
    }
}

void kontributorPalingAktif(ListKontributor LK, string bahasa) {
    // I.S. LK dan nama bahasa pemrograman terdefinisi
    // F.S. Menampilkan kontributor dengan akumulasi commit tertinggi pada repository berbahasa tsb
    adrKontributor terbaik = nullptr;
    int maks = 0;
    adrKontributor P = LK.first;
    while (P != nullptr) {
        int total = 0;
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            if (R->repo->info.bahasaUtama == bahasa) {
                total = total + R->commit;
            }
            R = R->next;
        }
        if (total > maks) {
            maks = total;
            terbaik = P;
        }
        P = P->next;
    }
    if (terbaik == nullptr) {
        cout << "Belum ada commit pada repo berbahasa " << bahasa << "." << endl;
    } else {
        cout << "Paling aktif di " << bahasa << ": @" << terbaik->info.username
             << " (" << maks << " commit)" << endl;
    }
}

void repoBersama(ListKontributor LK, string username1, string username2) {
    // I.S. LK, username1, dan username2 terdefinisi
    // F.S. Menampilkan daftar repository yang sama-sama dikontribusi oleh kedua kontributor tsb
    adrKontributor P1 = findKontributor(LK, username1);
    adrKontributor P2 = findKontributor(LK, username2);
    if (P1 == nullptr || P2 == nullptr) {
        cout << "Kontributor tidak ditemukan." << endl;
    } else {
        int n = 0;
        cout << "Repository bersama @" << username1 << " dan @" << username2 << ":" << endl;
        adrRelasi R = P1->firstRelasi;
        while (R != nullptr) {
            if (isRelated(P2, R->repo)) {
                cout << "  - " << R->repo->info.nama << endl;
                n++;
            }
            R = R->next;
        }
        if (n == 0) {
            cout << "  (tidak ada repository bersama)" << endl;
        }
    }
}
