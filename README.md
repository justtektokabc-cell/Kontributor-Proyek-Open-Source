# Kontributor-Proyek-Open-Source

Tugas Besar Struktur Data IF-49-REG10 — Topik 10: **Kontributor Proyek Open-Source** (**Kelompok apa?**), implementasi MLL-01 dan BST menggunakan C++.

## Deskripsi

Aplikasi *console* C++ untuk mengelola data kontributor, *repository open-source*, peran (`maintainer`/`contributor`), serta jumlah *commit*. Peringkat *repository* berdasarkan jumlah *star* dikelola menggunakan BST tanpa menduplikasi data utama.

## Fitur

- Tambah, cari, dan hapus kontributor, *repository*, serta relasi (tanpa duplikasi relasi)
- Tambah *star* (otomatis memperbarui posisi di BST) dan catat *commit*
- Tampilkan *repository trending* beserta `maintainer`-nya dan statistik/traversal BST
- Validasi penolakan hapus `maintainer` terakhir serta penghapusan *repository* menyeluruh
- Rekomendasi *repository* sesuai bahasa favorit, *repository* bersama, dan kontributor paling aktif per bahasa
- Opsi pemuatan data awal (*dummy data*), tampilan tabel berwarna ANSI, dan visualisasi pohon BST di terminal

## Struktur Data

- **MLL-01** (*relasi di dalam parent*): `ListKontributor` (*insert last*), `ListRepo` (*insert first*), dan list relasi (*insert after*, urut A–Z)
- **BST**: peringkat *repository* dengan *key* jumlah `star` (*key* kembar masuk ke *subtree* kanan, pencocokan `(star, nama)` saat pencarian/penghapusan spesifik)

## Cara Menjalankan

1. *Clone repository* ini:
   ```bash
   git clone [https://github.com/justtektokabc-cell/Kontributor-Proyek-Open-Source.git](https://github.com/justtektokabc-cell/Kontributor-Proyek-Open-Source.git)
   ```
2. **Code::Blocks:** buka file `.cbp`, lalu tekan *Build and Run* (`F9`).  
   **Terminal (`g++`):**
   ```bash
   g++ -std=c++11 main.cpp mll.cpp bst.cpp fitur.cpp -o open_source_tracker
   ./open_source_tracker
   ```
3. Pilih `y`/`n` untuk memuat data awal, lalu gunakan menu `[1]`–`[5]` untuk mengakses fitur (`[0]` untuk keluar).

## Anggota

- Hanif Bajri (103012500015)
- Gading Huga Pranata (103012500245)
- I Gusti Ngurah Bagus Arya Pangestu (103012500165)

> *Catatan: Perancangan lengkap, pseudocode, dan hasil pengujian tersedia pada laporan akhir Tugas Besar.*
