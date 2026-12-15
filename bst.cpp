#include "bst.h"

void createTree(adrNode &root) {
    // I.S. root sembarang
    // F.S. root terdefinisi sebagai pohon kosong (root = nullptr)
    root = nullptr;
}

adrNode alokasiNode(adrRepo C) {
    // I.S. C terdefinisi (bukan nullptr)
    // F.S. Mengembalikan alamat node BST baru yang menunjuk ke C (left & right = nullptr)
    adrNode N = new nodeBST;
    N->repo = C;
    N->left = nullptr;
    N->right = nullptr;
    return N;
}


void insertNode(adrNode &root, adrNode N) {
    // I.S. root terdefinisi (mungkin kosong), N sudah dialokasi
    // F.S. N disisipkan ke BST sesuai aturan (star < root ke kiri, star >= root ke kanan)
    if (root == nullptr) {
        root = N;
    } else if (N->repo->info.star < root->repo->info.star) {
        insertNode(root->left, N);
    } else {
        insertNode(root->right, N);
    }
}


adrNode searchByStar(adrNode root, int star) {
    // I.S. root terdefinisi, star terdefinisi
    // F.S. Mengembalikan alamat node pertama dengan jumlah star tsb, atau nullptr jika tidak ada
    adrNode hasil = nullptr;
    if (root != nullptr) {
        if (star == root->repo->info.star) {
            hasil = root;
        } else if (star < root->repo->info.star) {
            hasil = searchByStar(root->left, star);
        } else {
            hasil = searchByStar(root->right, star);
        }
    }
    return hasil;
}

adrNode searchNode(adrNode root, int star, string nama) {
    // I.S. root terdefinisi, star dan nama repository terdefinisi
    // F.S. Mengembalikan alamat node dengan star DAN nama repo yang sesuai, atau nullptr jika tidak ada
    adrNode hasil = nullptr;
    if (root != nullptr) {
        if (star < root->repo->info.star) {
            hasil = searchNode(root->left, star, nama);
        } else if (star == root->repo->info.star && nama == root->repo->info.nama) {
            hasil = root;
        } else {
            hasil = searchNode(root->right, star, nama);
        }
    }
    return hasil;
}

void tampilByStar(adrNode root, int star) {
    // I.S. root terdefinisi, star terdefinisi
    // F.S. Menampilkan seluruh repository yang memiliki jumlah star tsb (termasuk key kembar)
    if (root != nullptr) {
        if (star < root->repo->info.star) {
            tampilByStar(root->left, star);
        } else {
            if (star == root->repo->info.star) {
                cout << "  - ";
                showRepo(root->repo);
            }
            tampilByStar(root->right, star);
        }
    }
}

void deleteNode(adrNode &root, int star, string nama, bool &berhasil) {
    // I.S. root terdefinisi, star dan nama repository terdefinisi
    // F.S. Node dengan star DAN nama repo tsb dihapus (kasus daun, 1 anak, 2 anak);
    if (root == nullptr) {
        berhasil = false;
    } else if (star < root->repo->info.star) {
        deleteNode(root->left, star, nama, berhasil);
    } else if (star > root->repo->info.star || nama != root->repo->info.nama) {
        deleteNode(root->right, star, nama, berhasil);
    } else {
        berhasil = true;
        adrNode hapus = root;
        if (root->left == nullptr && root->right == nullptr) {
            root = nullptr;
            delete hapus;
        } else if (root->left == nullptr) {
            root = root->right;
            delete hapus;
        } else if (root->right == nullptr) {
            root = root->left;
            delete hapus;
        } else {
            adrNode succ = minNode(root->right);
            root->repo = succ->repo;
            bool dummy;
            deleteNode(root->right, succ->repo->info.star, succ->repo->info.nama, dummy);
        }
    }
}

void inOrder(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Menampilkan seluruh node BST secara In-Order (Kiri - Akar - Kanan / urut star menaik)
    if (root != nullptr) {
        inOrder(root->left);
        cout << root->repo->info.star << "(" << root->repo->info.nama << ") ";
        inOrder(root->right);
    }
}

void preOrder(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Menampilkan seluruh node BST secara Pre-Order (Akar - Kiri - Kanan)
    if (root != nullptr) {
        cout << root->repo->info.star << "(" << root->repo->info.nama << ") ";
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Menampilkan seluruh node BST secara Post-Order (Kiri - Kanan - Akar)
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        cout << root->repo->info.star << "(" << root->repo->info.nama << ") ";
    }
}

adrNode minNode(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Mengembalikan alamat node dengan star terkecil (paling kiri), atau nullptr jika kosong
    adrNode N = root;
    if (N != nullptr) {
        while (N->left != nullptr) {
            N = N->left;
        }
    }
    return N;
}

adrNode maxNode(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Mengembalikan alamat node dengan star terbesar (paling kanan), atau nullptr jika kosong
    adrNode N = root;
    if (N != nullptr) {
        while (N->right != nullptr) {
            N = N->right;
        }
    }
    return N;
}

int heightTree(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Mengembalikan tinggi pohon (pohon kosong = 0, hanya akar = 1)
    int h = 0;
    if (root != nullptr) {
        int hl = heightTree(root->left);
        int hr = heightTree(root->right);
        if (hl > hr) {
            h = hl + 1;
        } else {
            h = hr + 1;
        }
    }
    return h;
}

int countNode(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Mengembalikan jumlah total node di dalam pohon BST
    int n = 0;
    if (root != nullptr) {
        n = 1 + countNode(root->left) + countNode(root->right);
    }
    return n;
}

void isiKanvasPohon(adrNode root, int baris, int kolom, int offset, char kanvas[][260], char jenis[][260]) {
    // I.S. root, posisi (baris, kolom), jarak cabang offset, kanvas karakter, dan matriks jenis warna terdefinisi
    // F.S. Menggambar node [star] nama serta garis cabang siku ('|', '+', '-') ke dalam kanvas
    if (root != nullptr) {
        string starStr = "[" + to_string(root->repo->info.star) + "]";
        string nama = root->repo->info.nama;
        int maksNama = 14 - (int)starStr.length() - 1;
        if (maksNama < 3) {
            maksNama = 3;
        }
        if ((int)nama.length() > maksNama) {
            nama = nama.substr(0, maksNama - 2) + "..";
        }

        string label = starStr + " " + nama;
        int len = (int)label.length();
        int starLen = (int)starStr.length();
        int mulai = kolom - (len / 2);
        if (mulai < 0) {
            mulai = 0;
        }

        int i = 0;
        while (i < len && (mulai + i) < 260) {
            kanvas[baris][mulai + i] = label[i];
            if (i < starLen) {
                jenis[baris][mulai + i] = 'S';
            } else if (i > starLen) {
                jenis[baris][mulai + i] = 'N';
            }
            i++;
        }

        if (root->left != nullptr || root->right != nullptr) {
            kanvas[baris + 1][kolom] = '|';
            jenis[baris + 1][kolom] = 'G';

            int kiri = kolom - offset;
            int kanan = kolom + offset;
            if (kiri < 0) {
                kiri = 0;
            }
            if (kanan >= 260) {
                kanan = 259;
            }

            int batasAwal = kolom;
            int batasAkhir = kolom;
            if (root->left != nullptr) {
                batasAwal = kiri;
            }
            if (root->right != nullptr) {
                batasAkhir = kanan;
            }

            int c = batasAwal;
            while (c <= batasAkhir) {
                kanvas[baris + 2][c] = '-';
                jenis[baris + 2][c] = 'G';
                c++;
            }
            kanvas[baris + 2][kolom] = '+';

            if (root->left != nullptr) {
                kanvas[baris + 2][kiri] = '+';
                kanvas[baris + 3][kiri] = '|';
                jenis[baris + 3][kiri] = 'G';
                isiKanvasPohon(root->left, baris + 4, kiri, offset / 2, kanvas, jenis);
            }

            if (root->right != nullptr) {
                kanvas[baris + 2][kanan] = '+';
                kanvas[baris + 3][kanan] = '|';
                jenis[baris + 3][kanan] = 'G';
                isiKanvasPohon(root->right, baris + 4, kanan, offset / 2, kanvas, jenis);
            }
        }
    }
}

void tampilPohon(adrNode root, int level) {
    // I.S. root dan level terdefinisi
    // F.S. Menampilkan struktur pohon BST secara vertikal (root di atas, leaf di bawah) dengan konektor siku
    int tinggi = heightTree(root);
    if (tinggi == 0) {
        cout << "  (Pohon BST masih kosong)" << endl;
    } else if (tinggi <= 5) {
        int slot = 1;
        int k = 1;
        while (k < tinggi) {
            slot = slot * 2;
            k++;
        }
        int lebar = slot * 16;
        int maxBaris = (tinggi * 4) - 3;

        char kanvas[20][260];
        char jenis[20][260];
        int r = 0;
        while (r < maxBaris) {
            int c = 0;
            while (c < lebar) {
                kanvas[r][c] = ' ';
                jenis[r][c] = ' ';
                c++;
            }
            r++;
        }

        isiKanvasPohon(root, 0, lebar / 2, lebar / 4, kanvas, jenis);

        int minKolom = lebar;
        int maxKolom = 0;
        r = 0;
        while (r < maxBaris) {
            int c = 0;
            while (c < lebar) {
                if (kanvas[r][c] != ' ') {
                    if (c < minKolom) {
                        minKolom = c;
                    }
                    if (c > maxKolom) {
                        maxKolom = c;
                    }
                }
                c++;
            }
            r++;
        }

        int lebarGambar = (maxKolom - minKolom) + 1;
        int marginKiri = 2;
        if (lebarGambar < 64) {
            marginKiri = (68 - lebarGambar) / 2;
        }

        r = 0;
        while (r < maxBaris) {
            int batasKanan = maxKolom + 1;
            while (batasKanan > minKolom && kanvas[r][batasKanan - 1] == ' ') {
                batasKanan--;
            }

            int sp = 0;
            while (sp < marginKiri) {
                cout << " ";
                sp++;
            }

            int c = minKolom;
            while (c < batasKanan) {
                char j = jenis[r][c];
                if (j == 'G') {
                    cout << CLR_CYAN << kanvas[r][c] << CLR_RESET;
                } else if (j == 'S') {
                    cout << CLR_YELLOW << kanvas[r][c] << CLR_RESET;
                } else if (j == 'N') {
                    cout << CLR_BOLD << kanvas[r][c] << CLR_RESET;
                } else {
                    cout << kanvas[r][c];
                }
                c++;
            }
            cout << endl;
            r++;
        }
        cout << endl << "  Keterangan: " << CLR_YELLOW << "[star]" << CLR_RESET
             << " " << CLR_BOLD << "nama_repo" << CLR_RESET
             << " | Cabang kiri (<) | Cabang kanan (>=)" << endl;
    } else {
        if (root != nullptr) {
            int i = 0;
            while (i < level) {
                cout << "    ";
                i++;
            }
            if (level > 0) {
                cout << CLR_CYAN << "|-- " << CLR_RESET;
            }
            cout << CLR_YELLOW << "[" << root->repo->info.star << "] " << CLR_RESET
                 << CLR_BOLD << root->repo->info.nama << CLR_RESET << endl;
            tampilPohon(root->left, level + 1);
            tampilPohon(root->right, level + 1);
        }
    }
}
