#ifndef KASIRKU_CORE_H
#define KASIRKU_CORE_H

#define MAX_BARANG 500
#define FILE_DATA "data_barang.txt"
#define FILE_RIWAYAT "riwayat_transaksi.txt"

typedef struct {
    char kode[16];
    char nama[64];
    char kategori[32];
    int harga;
    int stok;
} Barang;

typedef enum {
    SORT_HARGA = 0,
    SORT_STOK  = 1,
    SORT_NAMA  = 2
} SortField;

/* Operasi File (.txt) */
int muat_data_txt(const char *filename, Barang daftar[], int max_data);
int simpan_data_txt(const char *filename, const Barang daftar[], int jumlah);
void buat_data_awal_jika_kosong(const char *filename);
int catat_transaksi_txt(const char *filename, const Barang *item, int qty, int total);

/* Operasi CRUD */
int cari_indeks_kode(const Barang daftar[], int jumlah, const char *kode);
int tambah_barang(Barang daftar[], int *jumlah, Barang baru);
int ubah_barang(Barang daftar[], int jumlah, int indeks, Barang diperbarui);
int hapus_barang(Barang daftar[], int *jumlah, int indeks);

/* Algoritma Sorting: Bubble Sort */
void bubble_sort_barang(Barang daftar[], int jumlah, SortField field, int ascending, int *jumlah_swap);

/* Algoritma Searching: Linear Search (case-insensitive substring pada kode/nama) */
int linear_search_barang(const Barang daftar[], int jumlah, const char *kata_kunci, int hasil_indeks[], int max_hasil);

/* Transaksi Kasir */
int proses_transaksi(Barang daftar[], int jumlah, int indeks, int qty, int *total_harga);

#endif /* KASIRKU_CORE_H */
