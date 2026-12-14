# KasirKu - Sistem Inventaris & Kasir Toko Harian (C Win32 GUI)

Proyek Besar **Praktikum Algoritma dan Pemrograman (Jobsheet 7 - Modul 7)**  
Program Studi D4 Teknologi Rekayasa Otomasi, Sekolah Vokasi, Universitas Diponegoro.

## Fitur Utama
- **Antarmuka Grafis (Win32 API GUI)**: Menggunakan komponen native Windows (`WC_LISTVIEW`, `ComboBox`, `GroupBox`, `StatusBar`), bukan aplikasi berbasis console/terminal.
- **CRUD Data Barang**: Tambah, Ubah, Hapus, dan Reset form dengan klik langsung pada baris tabel.
- **Algoritma Sorting (Bubble Sort)**: Mengurutkan data secara *Ascending* maupun *Descending* berdasarkan Harga, Stok, atau Nama Barang, lengkap dengan penghitung jumlah pertukaran (*swaps*).
- **Algoritma Searching (Linear Search)**: Pencarian *case-insensitive substring* pada Kode, Nama, maupun Kategori barang.
- **Kasir Cepat & Persistensi `.txt`**: Menghitung total belanja, mengurangi stok otomatis, menyimpan ke `data_barang.txt`, dan mencatat riwayat ke `riwayat_transaksi.txt`.

## Cara Compile & Jalankan di Windows (VS Code / MinGW GCC)
Buka terminal di folder proyek ini, lalu jalankan:
```bash
gcc kasirku_gui.c kasirku_core.c -o KasirKu.exe -mwindows -lcomctl32
./KasirKu.exe
```

## Cara Menjalankan Unit Test (Core Logic)
```bash
gcc test_core.c kasirku_core.c -o test_core
./test_core
```

## Cara Push ke GitHub via VS Code / Terminal
```bash
git init
git add .
git commit -m "UAS Praktikum Alpro: Aplikasi KasirKu Win32 GUI"
git branch -M main
git remote add origin https://github.com/<username>/<nama-repo>.git
git push -u origin main
```
