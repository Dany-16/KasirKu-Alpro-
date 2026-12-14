#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "kasirku_core.h"

int main(void) {
    const char *test_file = "/tmp/test_data_barang.txt";
    const char *test_log  = "/tmp/test_riwayat.txt";
    remove(test_file);
    remove(test_log);

    buat_data_awal_jika_kosong(test_file);
    Barang daftar[MAX_BARANG];
    int n = muat_data_txt(test_file, daftar, MAX_BARANG);
    assert(n == 10);

    /* Uji Tambah */
    Barang baru = {"BRG011", "Gula Pasir 1kg", "Sembako", 16500, 14};
    assert(tambah_barang(daftar, &n, baru) == 1);
    assert(n == 11);

    /* Uji Bubble Sort Harga Ascending */
    int swaps = 0;
    bubble_sort_barang(daftar, n, SORT_HARGA, 1, &swaps);
    assert(daftar[0].harga == 2500);
    assert(daftar[n - 1].harga == 72000);

    /* Uji Linear Search */
    int hasil[MAX_BARANG];
    int ketemu = linear_search_barang(daftar, n, "kopi", hasil, MAX_BARANG);
    assert(ketemu == 1);
    assert(strcmp(daftar[hasil[0]].kode, "BRG005") == 0);

    /* Uji Transaksi */
    int total = 0;
    int stok_awal = daftar[hasil[0]].stok;
    assert(proses_transaksi(daftar, n, hasil[0], 3, &total) == 1);
    assert(total == 7500);
    assert(daftar[hasil[0]].stok == stok_awal - 3);
    assert(catat_transaksi_txt(test_log, &daftar[hasil[0]], 3, total) == 1);

    /* Uji Simpan & Muat Ulang */
    assert(simpan_data_txt(test_file, daftar, n) == 1);
    Barang ulang[MAX_BARANG];
    int n2 = muat_data_txt(test_file, ulang, MAX_BARANG);
    assert(n2 == 11);

    printf("Semua pengujian unit kasirku_core.c LULUS! (Total data: %d, Swaps: %d)\n", n2, swaps);
    return 0;
}
