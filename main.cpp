#include "mll.h"
#include "bst.h"
#include "fitur.h"

string getColor(string namaWarna) {
    // I.S. namaWarna terdefinisi ("reset", "bold", "dim", "cyan", "green", "yellow", "red")
    // F.S. Mengembalikan kode escape sequence ANSI sesuai namaWarna
    string kode = "\033[0m";
    if (namaWarna == "bold") {
        kode = "\033[1m";
    } else if (namaWarna == "dim") {
        kode = "\033[2m";
    } else if (namaWarna == "cyan") {
        kode = "\033[36m";
    } else if (namaWarna == "green") {
        kode = "\033[32m";
    } else if (namaWarna == "yellow") {
        kode = "\033[33m";
    } else if (namaWarna == "red") {
        kode = "\033[31m";
    }
    return kode;
}

string repeatStr(string pola, int jumlah) {
    // I.S. pola dan jumlah terdefinisi
    // F.S. Mengembalikan string pola yang diulang sebanyak jumlah kali
    string hasil = "";
    int i = 0;
    while (i < jumlah) {
        hasil = hasil + pola;
        i++;
    }
    return hasil;
}

string padRight(string teks, int lebar) {
    // I.S. teks dan lebar kolom terdefinisi
    // F.S. Mengembalikan teks rata kiri sepanjang tepat lebar karakter
    string hasil = teks;
    if ((int)hasil.length() > lebar && lebar > 2) {
        hasil = hasil.substr(0, lebar - 2) + "..";
    }
    while ((int)hasil.length() < lebar) {
        hasil = hasil + " ";
    }
    return hasil;
}

void cetakBannerAwal(string versi) {
    // I.S. versi terdefinisi
    // F.S. Menampilkan banner utama aplikasi di awal eksekusi program
    string cCyan  = getColor("cyan");
    string cBold  = getColor("bold");
    string cYel   = getColor("yellow");
    string cReset = getColor("reset");

    cout << endl << cCyan
         << "+==================================================================+" << endl
         << "|  " << cBold << padRight("OPEN-SOURCE CONTRIBUTOR & REPOSITORY TRACKER", 62) << cReset << cCyan << "  |" << endl
         << "|  " << cYel  << padRight("Implementasi Multi Linked List (MLL-01) & Binary Search Tree", 62) << cReset << cCyan << "  |" << endl
         << "|  " << padRight("Topik 10 - Struktur Data IF-49-REG10 | " + versi, 62) << "  |" << endl
         << "+==================================================================+"
         << cReset << endl;
}

void cetakHeaderSection(string judul, string breadcrumb) {
    // I.S. judul dan breadcrumb terdefinisi
    // F.S. Menampilkan header halaman/menu berbingkai ganda selebar 68 karakter
    string cCyan  = getColor("cyan");
    string cBold  = getColor("bold");
    string cDim   = getColor("dim");
    string cReset = getColor("reset");

    cout << endl << cCyan
         << "+==================================================================+" << endl
         << "|  " << cBold << padRight(judul, 62) << cReset << cCyan << "  |" << endl
         << "|  " << cDim  << padRight(breadcrumb, 62) << cReset << cCyan << "  |" << endl
         << "+==================================================================+"
         << cReset << endl;
}

void cetakSubHeader(string judul) {
    // I.S. judul terdefinisi
    // F.S. Menampilkan pembatas sub-bagian output selebar 68 karakter
    string cCyan  = getColor("cyan");
    string cBold  = getColor("bold");
    string cReset = getColor("reset");

    cout << endl << cCyan
         << "+------------------------------------------------------------------+" << endl
         << "|  " << cBold << padRight(judul, 62) << cReset << cCyan << "  |" << endl
         << "+------------------------------------------------------------------+"
         << cReset << endl;
}

void cetakBarisInfo(string label, string nilai) {
    // I.S. label dan nilai terdefinisi
    // F.S. Menampilkan satu baris pasangan key-value rata di dalam kartu 68 karakter
    string cCyan  = getColor("cyan");
    string cBold  = getColor("bold");
    string cReset = getColor("reset");

    cout << cCyan << "|  " << cReset
         << padRight(label, 20) << ": "
         << cBold << padRight(nilai, 40) << cReset
         << cCyan << "  |" << cReset << endl;
}

void cetakFooterBox(string catatan) {
    // I.S. catatan terdefinisi (boleh kosong)
    // F.S. Menampilkan penutup bingkai kartu 68 karakter
    string cCyan  = getColor("cyan");
    string cDim   = getColor("dim");
    string cReset = getColor("reset");

    if (catatan != "") {
        cout << cCyan << "+------------------------------------------------------------------+" << endl
             << "|  " << cDim << padRight(catatan, 62) << cReset << cCyan << "  |" << endl;
    }
    cout << cCyan
         << "+==================================================================+"
         << cReset << endl;
}

void cetakStatus(string tipe, string pesan) {
    // I.S. tipe ("OK", "ERR", "INFO") dan pesan terdefinisi
    // F.S. Menampilkan pesan notifikasi berwarna dengan badge seragam
    string cReset = getColor("reset");
    string cBold  = getColor("bold");

    cout << endl;
    if (tipe == "OK") {
        cout << getColor("green") << cBold << "[  OK  ] " << cReset << pesan << endl;
    } else if (tipe == "ERR") {
        cout << getColor("red") << cBold << "[GAGAL ] " << cReset << pesan << endl;
    } else {
        cout << getColor("cyan") << cBold << "[INFO  ] " << cReset << pesan << endl;
    }
}

string inputString(string label) {
    // I.S. label terdefinisi
    // F.S. Membaca dan mengembalikan satu baris teks dari keyboard
    string s;
    cout << getColor("yellow") << "  > " << getColor("reset") << padRight(label, 30) << ": ";
    getline(cin >> ws, s);
    return s;
}

int inputInt(string label) {
    // I.S. label terdefinisi
    // F.S. Membaca dan mengembalikan bilangan bulat valid dari keyboard
    int x = 0;
    bool valid = false;
    while (!valid) {
        cout << getColor("yellow") << "  > " << getColor("reset") << padRight(label, 30) << ": ";
        if (cin >> x) {
            valid = true;
            string sisa;
            getline(cin, sisa);
        } else {
            cout << getColor("red") << "    [!] Input harus berupa angka bulat. Silakan ulangi."
                 << getColor("reset") << endl;
            cin.clear();
            string buang;
            getline(cin, buang);
        }
    }
    return x;
}

void jedaLayar(string pesan) {
    // I.S. pesan terdefinisi
    // F.S. Menahan tampilan layar sampai pengguna menekan tombol Enter
    cout << endl << getColor("dim") << "  " << pesan << getColor("reset");
    string tunggu;
    getline(cin, tunggu);
}

void isiDataAwal(ListKontributor &LK, ListRepo &LR, adrNode &root) {
    // I.S. LK, LR, dan root dalam kondisi kosong
    // F.S. LK, LR, dan root terisi data contoh (3 kontributor, 4 repository)
    Kontributor k;
    k.username = "andi"; k.nama = "Andi Pratama"; k.bahasaFavorit = "C++";
    insertLastKontributor(LK, alokasiKontributor(k));
    k.username = "sari"; k.nama = "Sari Dewi";    k.bahasaFavorit = "Python";
    insertLastKontributor(LK, alokasiKontributor(k));
    k.username = "budi"; k.nama = "Budi Santoso"; k.bahasaFavorit = "C++";
    insertLastKontributor(LK, alokasiKontributor(k));

    Repository r;
    r.nama = "fastjson"; r.bahasaUtama = "C++";    r.lisensi = "MIT";      r.star = 120;
    tambahRepoBaru(LK, LR, root, r, "andi");
    r.nama = "pydash";   r.bahasaUtama = "Python"; r.lisensi = "Apache-2"; r.star = 340;
    tambahRepoBaru(LK, LR, root, r, "sari");
    r.nama = "tinydb";   r.bahasaUtama = "C++";    r.lisensi = "GPL-3";    r.star = 75;
    tambahRepoBaru(LK, LR, root, r, "budi");
    r.nama = "mlkit";    r.bahasaUtama = "Python"; r.lisensi = "MIT";      r.star = 120;
    tambahRepoBaru(LK, LR, root, r, "sari");

    tambahRelasi(LK, LR, "andi", "pydash", "contributor");
    tambahRelasi(LK, LR, "budi", "fastjson", "contributor");
    tambahRelasi(LK, LR, "sari", "fastjson", "contributor");

    catatCommit(LK, LR, "andi", "fastjson", 40);
    catatCommit(LK, LR, "andi", "pydash", 5);
    catatCommit(LK, LR, "sari", "pydash", 88);
}

void cetakKartuKontributor(adrKontributor P) {
    // I.S. P terdefinisi (tidak nullptr)
    // F.S. Menampilkan kartu detail profil kontributor beserta tabel relasinya
    string cCyan  = getColor("cyan");
    string cBold  = getColor("bold");
    string cReset = getColor("reset");

    cetakSubHeader("PROFIL KONTRIBUTOR : @" + P->info.username);
    cetakBarisInfo("Username", "@" + P->info.username);
    cetakBarisInfo("Nama Lengkap", P->info.nama);
    cetakBarisInfo("Bahasa Favorit", P->info.bahasaFavorit);
    cetakBarisInfo("Jumlah Repository", to_string(countRepoDariKontributor(P)) + " repository");

    cout << cCyan
         << "+----+--------------------------------+---------------+------------+" << endl
         << "| " << cBold << padRight("No", 2) << cReset << cCyan
         << " | " << cBold << padRight("Nama Repository", 30) << cReset << cCyan
         << " | " << cBold << padRight("Peran", 13) << cReset << cCyan
         << " | " << cBold << padRight("Commit", 10) << cReset << cCyan << " |" << endl
         << "+----+--------------------------------+---------------+------------+"
         << cReset << endl;

    adrRelasi R = P->firstRelasi;
    if (R == nullptr) {
        cout << cCyan << "|  " << cReset
             << padRight("(Belum memiliki kontribusi pada repository mana pun)", 62)
             << cCyan << "  |" << cReset << endl;
    } else {
        int no = 1;
        while (R != nullptr) {
            cout << cCyan << "| " << cReset << padRight(to_string(no), 2)
                 << cCyan << " | " << cReset << padRight(R->repo->info.nama, 30)
                 << cCyan << " | " << cReset << padRight(R->peran, 13)
                 << cCyan << " | " << cReset << padRight(to_string(R->commit), 10)
                 << cCyan << " |" << cReset << endl;
            no++;
            R = R->next;
        }
    }
    cetakFooterBox("");
}

void cetakKartuRepository(ListKontributor LK, adrRepo C) {
    // I.S. LK dan C terdefinisi (C tidak nullptr)
    // F.S. Menampilkan kartu detail informasi repository beserta statistik relasi
    int totalKontrib = countKontributorDariRepo(LK, C);
    int totalMaint   = countMaintainer(LK, C);

    cetakSubHeader("DETAIL REPOSITORY : " + C->info.nama);
    cetakBarisInfo("Nama Repository", C->info.nama);
    cetakBarisInfo("Bahasa Utama", C->info.bahasaUtama);
    cetakBarisInfo("Lisensi", C->info.lisensi);
    cetakBarisInfo("Jumlah Star", to_string(C->info.star) + " star");
    cetakBarisInfo("Total Kontributor", to_string(totalKontrib) + " orang (" + to_string(totalMaint) + " maintainer)");
    cetakFooterBox("");
}

void tampilInfoBST(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Menampilkan ringkasan metrik, traversal, dan visualisasi pohon BST secara rapi
    string cCyan  = getColor("cyan");
    string cYel   = getColor("yellow");
    string cReset = getColor("reset");

    cetakSubHeader("STATISTIK & VISUALISASI BINARY SEARCH TREE (KEY = STAR)");

    string infoMin = "(pohon kosong)";
    string infoMax = "(pohon kosong)";
    if (root != nullptr) {
        adrNode nMin = minNode(root);
        adrNode nMax = maxNode(root);
        infoMin = to_string(nMin->repo->info.star) + " star (" + nMin->repo->info.nama + ")";
        infoMax = to_string(nMax->repo->info.star) + " star (" + nMax->repo->info.nama + ")";
    }

    cetakBarisInfo("Star Minimum", infoMin);
    cetakBarisInfo("Star Maksimum", infoMax);
    cetakBarisInfo("Tinggi Pohon", to_string(heightTree(root)) + " level");
    cetakBarisInfo("Jumlah Node", to_string(countNode(root)) + " repository");
    cetakFooterBox("Aturan key kembar: star bernilai sama masuk ke subtree kanan.");

    cout << endl << cYel << "  [Traversal In-Order   (Kiri - Akar - Kanan)] : " << cReset;
    inOrder(root);
    cout << endl << cYel << "  [Traversal Pre-Order  (Akar - Kiri - Kanan)] : " << cReset;
    preOrder(root);
    cout << endl << cYel << "  [Traversal Post-Order (Kiri - Kanan - Akar)] : " << cReset;
    postOrder(root);
    cout << endl;

    cetakSubHeader("STRUKTUR POHON BST (KANAN DI ATAS, KIRI DI BAWAH)");
    if (root == nullptr) {
        cout << "  (Pohon BST masih kosong)" << endl;
    } else {
        tampilPohon(root, 0);
    }
    cout << cCyan << "+------------------------------------------------------------------+" << cReset << endl;
}

void menuKontributor(ListKontributor &LK) {
    // I.S. LK terdefinisi
    // F.S. Menjalankan operasi tambah, hapus aman, atau cari kontributor sesuai pilihan user
    string cCyan  = getColor("cyan");
    string cReset = getColor("reset");
    int pilih = -1;

    while (pilih != 0) {
        cetakHeaderSection("KELOLA KONTRIBUTOR", "Menu Utama > 1. Kelola Kontributor");
        cout << cCyan
             << "|  " << cReset << padRight("[1] Tambah Kontributor Baru", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[2] Hapus Kontributor (Proteksi Maintainer Terakhir)", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[3] Cari & Lihat Profil Kontributor", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[0] Kembali ke Menu Utama", 62) << cCyan << "  |" << endl
             << "+------------------------------------------------------------------+"
             << cReset << endl;
        pilih = inputInt("Pilih aksi [0-3]");

        if (pilih == 1) {
            cetakSubHeader("FORM TAMBAH KONTRIBUTOR");
            Kontributor k;
            k.username      = inputString("Username (unik)");
            k.nama          = inputString("Nama Lengkap");
            k.bahasaFavorit = inputString("Bahasa Favorit");
            if (findKontributor(LK, k.username) == nullptr) {
                insertLastKontributor(LK, alokasiKontributor(k));
                cetakStatus("OK", "Kontributor @" + k.username + " berhasil ditambahkan (Insert Last).");
            } else {
                cetakStatus("ERR", "Username @" + k.username + " sudah terdaftar di sistem.");
            }
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 2) {
            cetakSubHeader("FORM HAPUS KONTRIBUTOR");
            string u = inputString("Username yang akan dihapus");
            if (hapusKontributorAman(LK, u)) {
                cetakStatus("OK", "Kontributor @" + u + " beserta seluruh relasinya berhasil dihapus.");
            } else if (findKontributor(LK, u) == nullptr) {
                cetakStatus("ERR", "Kontributor @" + u + " tidak ditemukan.");
            } else {
                cetakStatus("ERR", "Penghapusan dibatalkan demi menjaga integritas maintainer.");
            }
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 3) {
            cetakSubHeader("PENCARIAN KONTRIBUTOR");
            string u = inputString("Username yang dicari");
            adrKontributor P = findKontributor(LK, u);
            if (P != nullptr) {
                cetakKartuKontributor(P);
            } else {
                cetakStatus("ERR", "Kontributor @" + u + " tidak ditemukan.");
            }
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih != 0) {
            cetakStatus("ERR", "Pilihan tidak valid. Masukkan angka 0 sampai 3.");
        }
    }
}

void menuRepository(ListKontributor &LK, ListRepo &LR, adrNode &root) {
    // I.S. LK, LR, dan root terdefinisi
    // F.S. Menjalankan operasi tambah, hapus, cari, atau tambah star repository
    string cCyan  = getColor("cyan");
    string cReset = getColor("reset");
    int pilih = -1;

    while (pilih != 0) {
        cetakHeaderSection("KELOLA REPOSITORY", "Menu Utama > 2. Kelola Repository");
        cout << cCyan
             << "|  " << cReset << padRight("[1] Tambah Repository Baru (+ Maintainer Awal)", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[2] Hapus Repository (Hapus dari MLL & BST)", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[3] Cari & Lihat Detail Repository", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[4] Tambah Star Repository (Update Posisi BST)", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[0] Kembali ke Menu Utama", 62) << cCyan << "  |" << endl
             << "+------------------------------------------------------------------+"
             << cReset << endl;
        pilih = inputInt("Pilih aksi [0-4]");

        if (pilih == 1) {
            cetakSubHeader("FORM TAMBAH REPOSITORY BARU");
            Repository r;
            r.nama        = inputString("Nama Repository (unik)");
            r.bahasaUtama = inputString("Bahasa Utama");
            r.lisensi     = inputString("Lisensi (misal: MIT)");
            r.star        = inputInt("Jumlah Star Awal (>= 0)");
            string m      = inputString("Username Maintainer Awal");
            if (tambahRepoBaru(LK, LR, root, r, m)) {
                cetakStatus("OK", "Repository '" + r.nama + "' ditambahkan dengan maintainer @" + m + ".");
            } else {
                cetakStatus("ERR", "Gagal: nama repo duplikat, star < 0, atau maintainer tidak ditemukan.");
            }
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 2) {
            cetakSubHeader("FORM HAPUS REPOSITORY");
            string n = inputString("Nama repository yang dihapus");
            if (hapusRepoLengkap(LK, LR, root, n)) {
                cetakStatus("OK", "Repository '" + n + "' beserta seluruh relasi & node BST telah dihapus.");
            } else {
                cetakStatus("ERR", "Repository '" + n + "' tidak ditemukan.");
            }
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 3) {
            cetakSubHeader("PENCARIAN REPOSITORY");
            string n = inputString("Nama repository yang dicari");
            adrRepo C = findRepo(LR, n);
            if (C != nullptr) {
                cetakKartuRepository(LK, C);
            } else {
                cetakStatus("ERR", "Repository '" + n + "' tidak ditemukan.");
            }
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 4) {
            cetakSubHeader("TAMBAH STAR REPOSITORY");
            string n = inputString("Nama repository");
            int t    = inputInt("Jumlah tambahan star (> 0)");
            if (tambahStar(LR, root, n, t)) {
                adrRepo C = findRepo(LR, n);
                cetakStatus("OK", "Star '" + n + "' menjadi " + to_string(C->info.star) + " dan posisi BST diperbarui.");
            } else {
                cetakStatus("ERR", "Gagal: repository tidak ditemukan atau tambahan star <= 0.");
            }
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih != 0) {
            cetakStatus("ERR", "Pilihan tidak valid. Masukkan angka 0 sampai 4.");
        }
    }
}

void menuRelasi(ListKontributor &LK, ListRepo LR) {
    // I.S. LK dan LR terdefinisi
    // F.S. Menjalankan operasi tambah relasi, hapus relasi aman, catat commit, atau cek relasi
    string cCyan  = getColor("cyan");
    string cReset = getColor("reset");
    int pilih = -1;

    while (pilih != 0) {
        cetakHeaderSection("KELOLA RELASI & AKTIVITAS COMMIT", "Menu Utama > 3. Kelola Relasi & Commit");
        cout << cCyan
             << "|  " << cReset << padRight("[1] Tambah Relasi Kontributor ke Repository", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[2] Hapus Relasi (Tolak jika Maintainer Terakhir)", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[3] Catat Commit Kontributor", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[4] Cek Status Relasi Kontributor - Repository", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[0] Kembali ke Menu Utama", 62) << cCyan << "  |" << endl
             << "+------------------------------------------------------------------+"
             << cReset << endl;
        pilih = inputInt("Pilih aksi [0-4]");

        if (pilih == 1) {
            cetakSubHeader("TAMBAH RELASI BARU");
            string u = inputString("Username Kontributor");
            string n = inputString("Nama Repository");
            string p = inputString("Peran (maintainer/contributor)");
            if (tambahRelasi(LK, LR, u, n, p)) {
                cetakStatus("OK", "Relasi @" + u + " -> '" + n + "' (" + p + ") berhasil dibuat.");
            } else {
                cetakStatus("ERR", "Gagal: data tidak ada, relasi sudah terdaftar, atau peran salah.");
            }
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 2) {
            cetakSubHeader("HAPUS RELASI");
            string u = inputString("Username Kontributor");
            string n = inputString("Nama Repository");
            if (hapusRelasiAman(LK, LR, u, n)) {
                cetakStatus("OK", "Relasi @" + u + " dengan '" + n + "' berhasil dihapus.");
            } else if (findRelasi(findKontributor(LK, u), findRepo(LR, n)) == nullptr) {
                cetakStatus("ERR", "Relasi antara @" + u + " dan '" + n + "' tidak ditemukan.");
            } else {
                cetakStatus("ERR", "Penghapusan ditolak karena @" + u + " adalah maintainer terakhir.");
            }
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 3) {
            cetakSubHeader("CATAT COMMIT KONTRIBUTOR");
            string u = inputString("Username Kontributor");
            string n = inputString("Nama Repository");
            int j    = inputInt("Jumlah Commit Baru (> 0)");
            if (catatCommit(LK, LR, u, n, j)) {
                adrRelasi R = findRelasi(findKontributor(LK, u), findRepo(LR, n));
                cetakStatus("OK", "Commit dicatat. Total commit @" + u + " pada '" + n + "': " + to_string(R->commit) + ".");
            } else {
                cetakStatus("ERR", "Gagal: keduanya belum berelasi atau jumlah commit <= 0.");
            }
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 4) {
            cetakSubHeader("CEK STATUS RELASI");
            string u = inputString("Username Kontributor");
            string n = inputString("Nama Repository");
            adrKontributor P = findKontributor(LK, u);
            adrRepo C        = findRepo(LR, n);
            if (isRelated(P, C)) {
                adrRelasi R = findRelasi(P, C);
                cetakStatus("OK", "@" + u + " BERELASI dengan '" + n + "' sebagai " + R->peran + " (" + to_string(R->commit) + " commit).");
            } else {
                cetakStatus("INFO", "@" + u + " dan '" + n + "' TIDAK saling berelasi.");
            }
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih != 0) {
            cetakStatus("ERR", "Pilihan tidak valid. Masukkan angka 0 sampai 4.");
        }
    }
}

void menuLaporan(ListKontributor LK, ListRepo LR, adrNode root) {
    // I.S. LK, LR, dan root terdefinisi
    // F.S. Menampilkan data MLL dua arah, hitungan relasi, info BST, atau pencarian star
    string cCyan  = getColor("cyan");
    string cReset = getColor("reset");
    int pilih = -1;

    while (pilih != 0) {
        cetakHeaderSection("LAPORAN & STATISTIK STRUKTUR DATA", "Menu Utama > 4. Laporan & Statistik (MLL & BST)");
        cout << cCyan
             << "|  " << cReset << padRight("[1] Tampilkan Semua Kontributor beserta Repository", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[2] Tampilkan Semua Repository beserta Kontributor", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[3] Hitung Jumlah Relasi (Parent & Child)", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[4] Info Lengkap, Traversal, & Visualisasi Pohon BST", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[5] Cari Repository Berdasarkan Jumlah Star (BST)", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[0] Kembali ke Menu Utama", 62) << cCyan << "  |" << endl
             << "+------------------------------------------------------------------+"
             << cReset << endl;
        pilih = inputInt("Pilih aksi [0-5]");

        if (pilih == 1) {
            cetakSubHeader("DAFTAR SELURUH KONTRIBUTOR & REPOSITORY (MLL-01)");
            showAllKontributorDanRepo(LK);
            cout << cCyan << "+------------------------------------------------------------------+" << cReset << endl;
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 2) {
            cetakSubHeader("DAFTAR SELURUH REPOSITORY & KONTRIBUTOR (MLL-01)");
            showAllRepoDanKontributor(LK, LR);
            cout << cCyan << "+------------------------------------------------------------------+" << cReset << endl;
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 3) {
            cetakSubHeader("HITUNG JUMLAH RELASI");
            string u = inputString("Username (cek jumlah repo)");
            string n = inputString("Nama repo (cek kontributor)");
            adrKontributor P = findKontributor(LK, u);
            adrRepo C        = findRepo(LR, n);

            cetakSubHeader("HASIL PERHITUNGAN RELASI");
            if (P != nullptr) {
                cetakBarisInfo("Kontributor @" + u, to_string(countRepoDariKontributor(P)) + " repository");
            } else {
                cetakBarisInfo("Kontributor @" + u, "(Tidak ditemukan)");
            }
            if (C != nullptr) {
                cetakBarisInfo("Repository " + n, to_string(countKontributorDariRepo(LK, C)) + " kontributor (" + to_string(countMaintainer(LK, C)) + " maintainer)");
            } else {
                cetakBarisInfo("Repository " + n, "(Tidak ditemukan)");
            }
            cetakFooterBox("");
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 4) {
            tampilInfoBST(root);
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 5) {
            cetakSubHeader("PENCARIAN REPOSITORY BERDASARKAN STAR");
            int s = inputInt("Jumlah star yang dicari");
            cout << endl;
            if (searchByStar(root, s) != nullptr) {
                cetakStatus("OK", "Ditemukan repository dengan " + to_string(s) + " star:");
                tampilByStar(root, s);
            } else {
                cetakStatus("INFO", "Tidak ada repository dengan jumlah " + to_string(s) + " star.");
            }
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih != 0) {
            cetakStatus("ERR", "Pilihan tidak valid. Masukkan angka 0 sampai 5.");
        }
    }
}

void menuEksplorasi(ListKontributor LK, ListRepo LR, adrNode root) {
    // I.S. LK, LR, dan root terdefinisi
    // F.S. Menjalankan fitur repository trending dan tiga fitur saran analisis
    string cCyan  = getColor("cyan");
    string cReset = getColor("reset");
    int pilih = -1;

    while (pilih != 0) {
        cetakHeaderSection("FITUR TRENDING & REKOMENDASI ANALISIS", "Menu Utama > 5. Fitur Trending & Rekomendasi");
        cout << cCyan
             << "|  " << cReset << padRight("[1] Repository Trending (Star Tertinggi) + Maintainer", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[2] Rekomendasi Repository Sesuai Bahasa Favorit", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[3] Repository Bersama Dua Kontributor", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[4] Kontributor Paling Aktif per Bahasa Pemrograman", 62) << cCyan << "  |" << endl
             << "|  " << cReset << padRight("[0] Kembali ke Menu Utama", 62) << cCyan << "  |" << endl
             << "+------------------------------------------------------------------+"
             << cReset << endl;
        pilih = inputInt("Pilih aksi [0-4]");

        if (pilih == 1) {
            cetakSubHeader("PERINGKAT REPOSITORY TRENDING");
            int n = inputInt("Jumlah peringkat teratas");
            cout << endl;
            tampilTrending(root, LK, n);
            cout << cCyan << "+------------------------------------------------------------------+" << cReset << endl;
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 2) {
            cetakSubHeader("REKOMENDASI REPOSITORY");
            string u = inputString("Username Kontributor");
            cout << endl;
            rekomendasiRepo(LK, LR, u);
            cout << cCyan << "+------------------------------------------------------------------+" << cReset << endl;
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 3) {
            cetakSubHeader("CEK KOLABORASI DUA KONTRIBUTOR");
            string u1 = inputString("Username Kontributor 1");
            string u2 = inputString("Username Kontributor 2");
            cout << endl;
            repoBersama(LK, u1, u2);
            cout << cCyan << "+------------------------------------------------------------------+" << cReset << endl;
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih == 4) {
            cetakSubHeader("KONTRIBUTOR TERAKTIF BERDASARKAN BAHASA");
            string b = inputString("Bahasa Pemrograman");
            cout << endl;
            kontributorPalingAktif(LK, b);
            cout << cCyan << "+------------------------------------------------------------------+" << cReset << endl;
            jedaLayar("Tekan Enter untuk kembali...");
        } else if (pilih != 0) {
            cetakStatus("ERR", "Pilihan tidak valid. Masukkan angka 0 sampai 4.");
        }
    }
}

void tampilMenuUtama(string judul, int jmlKontrib, int jmlRepo) {
    // I.S. judul, jmlKontrib, dan jmlRepo terdefinisi
    // F.S. Menampilkan dashboard ringkas status data dan 5 menu utama ke layar
    string cCyan  = getColor("cyan");
    string cBold  = getColor("bold");
    string cYel   = getColor("yellow");
    string cReset = getColor("reset");

    string ringkasan = "Status Data Aktif : " + to_string(jmlKontrib) + " Kontributor | " + to_string(jmlRepo) + " Repository";

    cout << endl << cCyan
         << "+==================================================================+" << endl
         << "|  " << cBold << padRight(judul, 62) << cReset << cCyan << "  |" << endl
         << "|  " << cYel  << padRight(ringkasan, 62) << cReset << cCyan << "  |" << endl
         << "+==================================================================+" << endl
         << "|  " << cReset << padRight("[1] Kelola Kontributor", 62) << cCyan << "  |" << endl
         << "|  " << cReset << padRight("[2] Kelola Repository", 62) << cCyan << "  |" << endl
         << "|  " << cReset << padRight("[3] Kelola Relasi & Aktivitas Commit", 62) << cCyan << "  |" << endl
         << "|  " << cReset << padRight("[4] Laporan & Statistik (MLL & BST)", 62) << cCyan << "  |" << endl
         << "|  " << cReset << padRight("[5] Fitur Trending & Rekomendasi", 62) << cCyan << "  |" << endl
         << "+------------------------------------------------------------------+" << endl
         << "|  " << cReset << padRight("[0] Keluar Program", 62) << cCyan << "  |" << endl
         << "+==================================================================+"
         << cReset << endl;
}

int hitungTotalKontributor(ListKontributor LK) {
    // I.S. LK terdefinisi
    // F.S. Mengembalikan jumlah total elemen parent di dalam ListKontributor
    int n = 0;
    adrKontributor P = LK.first;
    while (P != nullptr) {
        n++;
        P = P->next;
    }
    return n;
}

int main() {
    ListKontributor LK;
    ListRepo LR;
    adrNode root;

    createListKontributor(LK);
    createListRepo(LR);
    createTree(root);

    cetakBannerAwal("2026/2027");

    string muat = inputString("Muat data awal contoh? (y/n)");
    if (muat == "y" || muat == "Y") {
        isiDataAwal(LK, LR, root);
        cetakStatus("OK", "Data awal contoh dimuat (3 Kontributor, 4 Repository, dan Relasi).");
    } else {
        cetakStatus("INFO", "Program dimulai dalam keadaan struktur data kosong.");
    }

    int pilihan = -1;
    while (pilihan != 0) {
        tampilMenuUtama("MENU UTAMA - PLATFORM KONTRIBUTOR OPEN-SOURCE",
                        hitungTotalKontributor(LK), countNode(root));
        pilihan = inputInt("Masukkan pilihan [0-5]");

        if (pilihan == 1) {
            menuKontributor(LK);
        } else if (pilihan == 2) {
            menuRepository(LK, LR, root);
        } else if (pilihan == 3) {
            menuRelasi(LK, LR);
        } else if (pilihan == 4) {
            menuLaporan(LK, LR, root);
        } else if (pilihan == 5) {
            menuEksplorasi(LK, LR, root);
        } else if (pilihan != 0) {
            cetakStatus("ERR", "Menu tidak tersedia. Masukkan angka 0 sampai 5.");
        }
    }

    cetakHeaderSection("PROGRAM SELESAI", "Terima kasih telah menggunakan aplikasi ini.");
    return 0;
}
