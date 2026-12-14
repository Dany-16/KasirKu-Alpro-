#include "kasirku_core.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

static void to_lower_str(const char *src, char *dst, size_t max_len) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < max_len) {
        dst[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dst[i] = '\0';
}

static int str_cmp_ci(const char *a, const char *b) {
    char la[128], lb[128];
    to_lower_str(a, la, sizeof(la));
    to_lower_str(b, lb, sizeof(lb));
    return strcmp(la, lb);
}

int muat_data_txt(const char *filename, Barang daftar[], int max_data) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        return 0;
    }

    char line[256];
    int count = 0;
    while (fgets(line, sizeof(line), fp) != NULL && count < max_data) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len == 0 || line[0] == '#') {
            continue;
        }

        Barang b;
        memset(&b, 0, sizeof(b));
        if (sscanf(line, "%15[^|]|%63[^|]|%31[^|]|%d|%d",
                   b.kode, b.nama, b.kategori, &b.harga, &b.stok) == 5) {
            daftar[count++] = b;
        }
    }

    fclose(fp);
    return count;
}

int simpan_data_txt(const char *filename, const Barang daftar[], int jumlah) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        return 0;
    }

    for (int i = 0; i < jumlah; i++) {
        fprintf(fp, "%s|%s|%s|%d|%d\n",
                daftar[i].kode,
                daftar[i].nama,
                daftar[i].kategori,
                daftar[i].harga,
                daftar[i].stok);
    }

    fclose(fp);
    return 1;
}

void buat_data_awal_jika_kosong(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp) {
        fclose(fp);
        return;
    }

    Barang awal[10] = {
        {"BRG001", "Mie Instan Goreng", "Makanan", 3500, 48},
        {"BRG002", "Air Mineral 600ml", "Minuman", 4000, 36},
        {"BRG003", "Beras Premium 5kg", "Sembako", 72000, 12},
        {"BRG004", "Minyak Goreng 1L", "Sembako", 17500, 20},
        {"BRG005", "Kopi Sachet Susu", "Minuman", 2500, 60},
        {"BRG006", "Sabun Mandi Cair", "Kebersihan", 24000, 15},
        {"BRG007", "Pasta Gigi Mint", "Kebersihan", 14500, 18},
        {"BRG008", "Roti Tawar Kupas", "Makanan", 16000, 10},
        {"BRG009", "Susu UHT Cokelat", "Minuman", 6500, 25},
        {"BRG010", "Teh Celup Kotak", "Minuman", 8500, 22}
    };

    simpan_data_txt(filename, awal, 10);
}

int catat_transaksi_txt(const char *filename, const Barang *item, int qty, int total) {
    FILE *fp = fopen(filename, "a");
    if (!fp) {
        return 0;
    }

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char waktu[32] = "0000-00-00 00:00:00";
    if (t) {
        strftime(waktu, sizeof(waktu), "%Y-%m-%d %H:%M:%S", t);
    }

    fprintf(fp, "[%s] %s | %s | Qty: %d | Harga: Rp %d | Total: Rp %d\n",
            waktu, item->kode, item->nama, qty, item->harga, total);

    fclose(fp);
    return 1;
}

int cari_indeks_kode(const Barang daftar[], int jumlah, const char *kode) {
    for (int i = 0; i < jumlah; i++) {
        if (str_cmp_ci(daftar[i].kode, kode) == 0) {
            return i;
        }
    }
    return -1;
}

int tambah_barang(Barang daftar[], int *jumlah, Barang baru) {
    if (*jumlah >= MAX_BARANG) {
        return 0;
    }
    if (strlen(baru.kode) == 0 || strlen(baru.nama) == 0 || baru.harga < 0 || baru.stok < 0) {
        return -1;
    }
    if (cari_indeks_kode(daftar, *jumlah, baru.kode) != -1) {
        return -2; /* Kode duplikat */
    }
    daftar[*jumlah] = baru;
    (*jumlah)++;
    return 1;
}

int ubah_barang(Barang daftar[], int jumlah, int indeks, Barang diperbarui) {
    if (indeks < 0 || indeks >= jumlah) {
        return 0;
    }
    if (strlen(diperbarui.kode) == 0 || strlen(diperbarui.nama) == 0 || diperbarui.harga < 0 || diperbarui.stok < 0) {
        return -1;
    }
    int dup = cari_indeks_kode(daftar, jumlah, diperbarui.kode);
    if (dup != -1 && dup != indeks) {
        return -2;
    }
    daftar[indeks] = diperbarui;
    return 1;
}

int hapus_barang(Barang daftar[], int *jumlah, int indeks) {
    if (indeks < 0 || indeks >= *jumlah) {
        return 0;
    }
    for (int i = indeks; i < (*jumlah) - 1; i++) {
        daftar[i] = daftar[i + 1];
    }
    (*jumlah)--;
    return 1;
}

void bubble_sort_barang(Barang daftar[], int jumlah, SortField field, int ascending, int *jumlah_swap) {
    int swaps = 0;
    for (int i = 0; i < jumlah - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < jumlah - i - 1; j++) {
            int cmp = 0;
            if (field == SORT_HARGA) {
                cmp = (daftar[j].harga > daftar[j + 1].harga) ? 1 : ((daftar[j].harga < daftar[j + 1].harga) ? -1 : 0);
            } else if (field == SORT_STOK) {
                cmp = (daftar[j].stok > daftar[j + 1].stok) ? 1 : ((daftar[j].stok < daftar[j + 1].stok) ? -1 : 0);
            } else {
                cmp = str_cmp_ci(daftar[j].nama, daftar[j + 1].nama);
            }

            int perlu_tukar = ascending ? (cmp > 0) : (cmp < 0);
            if (perlu_tukar) {
                Barang tmp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = tmp;
                swaps++;
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
    if (jumlah_swap) {
        *jumlah_swap = swaps;
    }
}

int linear_search_barang(const Barang daftar[], int jumlah, const char *kata_kunci, int hasil_indeks[], int max_hasil) {
    char key_lower[128];
    to_lower_str(kata_kunci, key_lower, sizeof(key_lower));

    int found = 0;
    for (int i = 0; i < jumlah && found < max_hasil; i++) {
        if (strlen(key_lower) == 0) {
            hasil_indeks[found++] = i;
            continue;
        }

        char kode_l[16], nama_l[64], kat_l[32];
        to_lower_str(daftar[i].kode, kode_l, sizeof(kode_l));
        to_lower_str(daftar[i].nama, nama_l, sizeof(nama_l));
        to_lower_str(daftar[i].kategori, kat_l, sizeof(kat_l));

        if (strstr(kode_l, key_lower) != NULL ||
            strstr(nama_l, key_lower) != NULL ||
            strstr(kat_l, key_lower) != NULL) {
            hasil_indeks[found++] = i;
        }
    }
    return found;
}

int proses_transaksi(Barang daftar[], int jumlah, int indeks, int qty, int *total_harga) {
    if (indeks < 0 || indeks >= jumlah) {
        return 0;
    }
    if (qty <= 0) {
        return -1;
    }
    if (qty > daftar[indeks].stok) {
        return -2; /* Stok tidak cukup */
    }
    daftar[indeks].stok -= qty;
    if (total_harga) {
        *total_harga = qty * daftar[indeks].harga;
    }
    return 1;
}
