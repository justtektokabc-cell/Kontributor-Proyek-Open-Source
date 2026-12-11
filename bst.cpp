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
    //      berhasil bernilai true jika node ditemukan dan terhapus, false jika tidak ada
    if (root == nullptr) {
        berhasil = false;
    } else if (star < root->repo->info.star) {
        deleteNode(root->left, star, nama, berhasil);
    } else if (star > root->repo->info.star || nama != root->repo->info.nama) {
        // Mengarah ke kanan jika star lebih besar, atau star kembar tetapi nama repo berbeda
        deleteNode(root->right, star, nama, berhasil);
    } else {
        berhasil = true;
        adrNode hapus = root;
        if (root->left == nullptr && root->right == nullptr) {
            // Kasus 1: Node daun (tidak punya anak)
            root = nullptr;
            delete hapus;
        } else if (root->left == nullptr) {
            // Kasus 2a: Hanya punya satu anak kanan
            root = root->right;
            delete hapus;
        } else if (root->right == nullptr) {
            // Kasus 2b: Hanya punya satu anak kiri
            root = root->left;
            delete hapus;
        } else {
            // Kasus 3: Punya dua anak (ganti dengan node terkecil di subtree kanan / in-order successor)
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

void tampilPohon(adrNode root, int level) {
    // I.S. root terdefinisi, level merupakan kedalaman node saat ini (awal pemanggilan = 0)
    // F.S. Menampilkan struktur pohon BST secara visual dengan garis cabang ke layar
    if (root != nullptr) {
        tampilPohon(root->right, level + 1);
        int i = 0;
        while (i < level) {
            cout << "        ";
            i++;
        }
        if (level > 0) {
            cout << CLR_CYAN << "|-- " << CLR_RESET;
        }
        cout << CLR_YELLOW << "[" << root->repo->info.star << " star] " << CLR_RESET
             << root->repo->info.nama << endl;
        tampilPohon(root->left, level + 1);
    }
}
