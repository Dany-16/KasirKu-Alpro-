#define _WIN32_IE 0x0500
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kasirku_core.h"

/* ID Kontrol UI */
#define ID_EDIT_KODE      101
#define ID_EDIT_NAMA      102
#define ID_COMBO_KATEGORI 103
#define ID_EDIT_HARGA     104
#define ID_EDIT_STOK      105
#define ID_BTN_TAMBAH     106
#define ID_BTN_UBAH       107
#define ID_BTN_HAPUS      108
#define ID_BTN_BERSIH     109

#define ID_EDIT_QTY       110
#define ID_BTN_BELI       111
#define ID_BTN_SIMPAN     112
#define ID_BTN_MUAT       113

#define ID_EDIT_CARI      120
#define ID_BTN_CARI       121
#define ID_BTN_RESET      122
#define ID_COMBO_SORT     123
#define ID_BTN_SORT_ASC   124
#define ID_BTN_SORT_DESC  125
#define ID_LISTVIEW       130
#define ID_STATUSBAR      131

/* State Global */
static Barang g_daftar[MAX_BARANG];
static int g_jumlah = 0;
static int g_tampil_indeks[MAX_BARANG];
static int g_jumlah_tampil = 0;
static int g_selected_real_idx = -1;

/* Handle Kontrol */
static HWND hEditKode, hEditNama, hComboKat, hEditHarga, hEditStok;
static HWND hEditQty, hEditCari, hComboSort, hListView, hStatus;
static HFONT hFontUI, hFontTitle, hFontSub;
static HBRUSH hBrushHeader;

static void set_status(const char *msg) {
    SendMessageA(hStatus, SB_SETTEXTA, 0, (LPARAM)msg);
}

static void refresh_listview(const int indeks_list[], int count) {
    ListView_DeleteAllItems(hListView);
    g_jumlah_tampil = count;

    for (int i = 0; i < count; i++) {
        int real_idx = indeks_list[i];
        g_tampil_indeks[i] = real_idx;
        const Barang *b = &g_daftar[real_idx];

        LVITEMA item;
        memset(&item, 0, sizeof(item));
        item.mask = LVIF_TEXT;
        item.iItem = i;
        item.iSubItem = 0;
        item.pszText = (LPSTR)b->kode;
        ListView_InsertItem(hListView, &item);

        char bufHarga[32], bufStok[16];
        sprintf(bufHarga, "Rp %d", b->harga);
        sprintf(bufStok, "%d", b->stok);

        ListView_SetItemText(hListView, i, 1, (LPSTR)b->nama);
        ListView_SetItemText(hListView, i, 2, (LPSTR)b->kategori);
        ListView_SetItemText(hListView, i, 3, bufHarga);
        ListView_SetItemText(hListView, i, 4, bufStok);
    }
}

static void tampilkan_semua(void) {
    int all[MAX_BARANG];
    for (int i = 0; i < g_jumlah; i++) {
        all[i] = i;
    }
    refresh_listview(all, g_jumlah);
}

static void bersihkan_form(void) {
    SetWindowTextA(hEditKode, "");
    SetWindowTextA(hEditNama, "");
    SendMessageA(hComboKat, CB_SETCURSEL, 0, 0);
    SetWindowTextA(hEditHarga, "");
    SetWindowTextA(hEditStok, "");
    SetWindowTextA(hEditQty, "1");
    g_selected_real_idx = -1;
}

static Barang baca_form(int *ok) {
    Barang b;
    memset(&b, 0, sizeof(b));
    char bufHarga[32], bufStok[32];

    GetWindowTextA(hEditKode, b.kode, sizeof(b.kode));
    GetWindowTextA(hEditNama, b.nama, sizeof(b.nama));
    GetWindowTextA(hComboKat, b.kategori, sizeof(b.kategori));
    GetWindowTextA(hEditHarga, bufHarga, sizeof(bufHarga));
    GetWindowTextA(hEditStok, bufStok, sizeof(bufStok));

    if (strlen(b.kode) == 0 || strlen(b.nama) == 0 || strlen(bufHarga) == 0 || strlen(bufStok) == 0) {
        *ok = 0;
        return b;
    }

    b.harga = atoi(bufHarga);
    b.stok = atoi(bufStok);
    *ok = 1;
    return b;
}

static void init_listview_columns(HWND hLV) {
    ListView_SetExtendedListViewStyle(hLV, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    const char *headers[] = {"Kode", "Nama Barang", "Kategori", "Harga", "Stok"};
    int widths[] = {80, 210, 110, 110, 65};

    for (int i = 0; i < 5; i++) {
        LVCOLUMNA col;
        memset(&col, 0, sizeof(col));
        col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
        col.cx = widths[i];
        col.pszText = (LPSTR)headers[i];
        ListView_InsertColumn(hLV, i, &col);
    }
}

static void set_font_recursive(HWND hwnd, HFONT font) {
    SendMessageA(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
}

static void create_controls(HWND hwnd) {
    hFontUI = CreateFontA(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                          DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                          CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    hFontTitle = CreateFontA(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    hFontSub = CreateFontA(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                           DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                           CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    hBrushHeader = CreateSolidBrush(RGB(15, 41, 66));

    /* Panel Kiri: Form Barang */
    HWND grpForm = CreateWindowA("BUTTON", "Data Barang (CRUD)", WS_CHILD | WS_VISIBLE | BS_GROUPBOX,
                                 16, 76, 320, 315, hwnd, NULL, NULL, NULL);
    set_font_recursive(grpForm, hFontUI);

    const char *labels[] = {"Kode Barang", "Nama Barang", "Kategori", "Harga (Rp)", "Stok"};
    int yPos[] = {105, 145, 185, 225, 265};
    for (int i = 0; i < 5; i++) {
        HWND lbl = CreateWindowA("STATIC", labels[i], WS_CHILD | WS_VISIBLE,
                                 30, yPos[i] + 3, 95, 20, hwnd, NULL, NULL, NULL);
        set_font_recursive(lbl, hFontUI);
    }

    hEditKode = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                130, 105, 190, 24, hwnd, (HMENU)ID_EDIT_KODE, NULL, NULL);
    hEditNama = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                130, 145, 190, 24, hwnd, (HMENU)ID_EDIT_NAMA, NULL, NULL);
    hComboKat = CreateWindowA("COMBOBOX", "", WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST,
                              130, 185, 190, 140, hwnd, (HMENU)ID_COMBO_KATEGORI, NULL, NULL);
    const char *kats[] = {"Makanan", "Minuman", "Sembako", "Kebersihan", "Alat Tulis", "Lainnya"};
    for (int i = 0; i < 6; i++) {
        SendMessageA(hComboKat, CB_ADDSTRING, 0, (LPARAM)kats[i]);
    }
    SendMessageA(hComboKat, CB_SETCURSEL, 0, 0);

    hEditHarga = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "", WS_CHILD | WS_VISIBLE | ES_NUMBER,
                                 130, 225, 190, 24, hwnd, (HMENU)ID_EDIT_HARGA, NULL, NULL);
    hEditStok = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "", WS_CHILD | WS_VISIBLE | ES_NUMBER,
                                130, 265, 190, 24, hwnd, (HMENU)ID_EDIT_STOK, NULL, NULL);

    HWND bTambah = CreateWindowA("BUTTON", "Tambah", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                 30, 308, 68, 30, hwnd, (HMENU)ID_BTN_TAMBAH, NULL, NULL);
    HWND bUbah = CreateWindowA("BUTTON", "Ubah", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                               104, 308, 68, 30, hwnd, (HMENU)ID_BTN_UBAH, NULL, NULL);
    HWND bHapus = CreateWindowA("BUTTON", "Hapus", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                178, 308, 68, 30, hwnd, (HMENU)ID_BTN_HAPUS, NULL, NULL);
    HWND bBersih = CreateWindowA("BUTTON", "Reset", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                 252, 308, 68, 30, hwnd, (HMENU)ID_BTN_BERSIH, NULL, NULL);

    /* Panel Kiri Bawah: Kasir & File */
    HWND grpKasir = CreateWindowA("BUTTON", "Kasir Cepat & File (.txt)", WS_CHILD | WS_VISIBLE | BS_GROUPBOX,
                                  16, 405, 320, 175, hwnd, NULL, NULL, NULL);
    set_font_recursive(grpKasir, hFontUI);

    HWND lblQty = CreateWindowA("STATIC", "Jumlah Beli", WS_CHILD | WS_VISIBLE,
                                30, 438, 95, 20, hwnd, NULL, NULL, NULL);
    hEditQty = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "1", WS_CHILD | WS_VISIBLE | ES_NUMBER,
                               130, 435, 80, 24, hwnd, (HMENU)ID_EDIT_QTY, NULL, NULL);
    HWND bBeli = CreateWindowA("BUTTON", "Proses Beli", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                               220, 433, 100, 28, hwnd, (HMENU)ID_BTN_BELI, NULL, NULL);

    HWND bSimpan = CreateWindowA("BUTTON", "Simpan ke .txt", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                 30, 485, 140, 32, hwnd, (HMENU)ID_BTN_SIMPAN, NULL, NULL);
    HWND bMuat = CreateWindowA("BUTTON", "Muat Ulang .txt", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                               180, 485, 140, 32, hwnd, (HMENU)ID_BTN_MUAT, NULL, NULL);

    HWND lblNote = CreateWindowA("STATIC", "Klik baris pada tabel untuk edit/beli.", WS_CHILD | WS_VISIBLE,
                                 30, 535, 290, 22, hwnd, NULL, NULL, NULL);

    /* Panel Kanan: Searching, Sorting & ListView */
    HWND grpTable = CreateWindowA("BUTTON", "Daftar Inventaris (Bubble Sort & Linear Search)", WS_CHILD | WS_VISIBLE | BS_GROUPBOX,
                                  350, 76, 602, 504, hwnd, NULL, NULL, NULL);
    set_font_recursive(grpTable, hFontUI);

    HWND lblCari = CreateWindowA("STATIC", "Cari:", WS_CHILD | WS_VISIBLE,
                                 366, 108, 36, 20, hwnd, NULL, NULL, NULL);
    hEditCari = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                404, 105, 165, 24, hwnd, (HMENU)ID_EDIT_CARI, NULL, NULL);
    HWND bCari = CreateWindowA("BUTTON", "Cari", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                               575, 104, 58, 26, hwnd, (HMENU)ID_BTN_CARI, NULL, NULL);
    HWND bResetCari = CreateWindowA("BUTTON", "Semua", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                    638, 104, 62, 26, hwnd, (HMENU)ID_BTN_RESET, NULL, NULL);

    hComboSort = CreateWindowA("COMBOBOX", "", WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST,
                               715, 105, 95, 100, hwnd, (HMENU)ID_COMBO_SORT, NULL, NULL);
    SendMessageA(hComboSort, CB_ADDSTRING, 0, (LPARAM)"Harga");
    SendMessageA(hComboSort, CB_ADDSTRING, 0, (LPARAM)"Stok");
    SendMessageA(hComboSort, CB_ADDSTRING, 0, (LPARAM)"Nama");
    SendMessageA(hComboSort, CB_SETCURSEL, 0, 0);

    HWND bAsc = CreateWindowA("BUTTON", "Asc", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                              816, 104, 56, 26, hwnd, (HMENU)ID_BTN_SORT_ASC, NULL, NULL);
    HWND bDesc = CreateWindowA("BUTTON", "Desc", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                               878, 104, 58, 26, hwnd, (HMENU)ID_BTN_SORT_DESC, NULL, NULL);

    hListView = CreateWindowExA(WS_EX_CLIENTEDGE, WC_LISTVIEWA, "",
                                WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL,
                                366, 142, 572, 424, hwnd, (HMENU)ID_LISTVIEW, NULL, NULL);
    init_listview_columns(hListView);

    hStatus = CreateWindowExA(0, STATUSCLASSNAMEA, NULL, WS_CHILD | WS_VISIBLE,
                              0, 0, 0, 0, hwnd, (HMENU)ID_STATUSBAR, NULL, NULL);

    HWND ctrls[] = {
        hEditKode, hEditNama, hComboKat, hEditHarga, hEditStok,
        bTambah, bUbah, bHapus, bBersih, lblQty, hEditQty, bBeli,
        bSimpan, bMuat, lblNote, lblCari, hEditCari, bCari, bResetCari,
        hComboSort, bAsc, bDesc, hListView, hStatus
    };
    for (int i = 0; i < (int)(sizeof(ctrls) / sizeof(ctrls[0])); i++) {
        set_font_recursive(ctrls[i], hFontUI);
    }
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            create_controls(hwnd);
            buat_data_awal_jika_kosong(FILE_DATA);
            g_jumlah = muat_data_txt(FILE_DATA, g_daftar, MAX_BARANG);
            tampilkan_semua();
            char status[128];
            sprintf(status, "Siap. Memuat %d barang dari %s", g_jumlah, FILE_DATA);
            set_status(status);
            return 0;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            RECT hdr = {0, 0, 980, 62};
            FillRect(hdc, &hdr, hBrushHeader);

            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(255, 255, 255));
            SelectObject(hdc, hFontTitle);
            TextOutA(hdc, 20, 10, "KasirKu - Sistem Inventaris & Kasir Toko Harian", 47);

            SetTextColor(hdc, RGB(153, 246, 228));
            SelectObject(hdc, hFontSub);
            TextOutA(hdc, 20, 36, "Praktikum Alpro Modul 7 | Bubble Sort, Linear Search & Persistensi .txt", 71);

            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_NOTIFY: {
            LPNMHDR nmhdr = (LPNMHDR)lParam;
            if (nmhdr->idFrom == ID_LISTVIEW && nmhdr->code == NM_CLICK) {
                int sel = ListView_GetNextItem(hListView, -1, LVNI_SELECTED);
                if (sel >= 0 && sel < g_jumlah_tampil) {
                    int real_idx = g_tampil_indeks[sel];
                    g_selected_real_idx = real_idx;
                    const Barang *b = &g_daftar[real_idx];

                    SetWindowTextA(hEditKode, b->kode);
                    SetWindowTextA(hEditNama, b->nama);
                    int idxKat = (int)SendMessageA(hComboKat, CB_FINDSTRINGEXACT, -1, (LPARAM)b->kategori);
                    if (idxKat != CB_ERR) {
                        SendMessageA(hComboKat, CB_SETCURSEL, idxKat, 0);
                    }
                    char buf[32];
                    sprintf(buf, "%d", b->harga);
                    SetWindowTextA(hEditHarga, buf);
                    sprintf(buf, "%d", b->stok);
                    SetWindowTextA(hEditStok, buf);

                    char msgBuf[128];
                    sprintf(msgBuf, "Dipilih: %s (%s) - Rp %d | Stok: %d", b->nama, b->kode, b->harga, b->stok);
                    set_status(msgBuf);
                }
            }
            return 0;
        }

        case WM_COMMAND: {
            int id = LOWORD(wParam);
            switch (id) {
                case ID_BTN_TAMBAH: {
                    int ok = 0;
                    Barang b = baca_form(&ok);
                    if (!ok) {
                        MessageBoxA(hwnd, "Lengkapi semua kolom barang terlebih dahulu.", "Validasi", MB_ICONWARNING);
                        break;
                    }
                    int res = tambah_barang(g_daftar, &g_jumlah, b);
                    if (res == 1) {
                        simpan_data_txt(FILE_DATA, g_daftar, g_jumlah);
                        tampilkan_semua();
                        bersihkan_form();
                        set_status("Barang berhasil ditambahkan dan disimpan ke data_barang.txt.");
                    } else if (res == -2) {
                        MessageBoxA(hwnd, "Kode barang sudah terdaftar!", "Duplikat", MB_ICONERROR);
                    } else {
                        MessageBoxA(hwnd, "Gagal menambah barang. Periksa input atau kapasitas.", "Error", MB_ICONERROR);
                    }
                    break;
                }

                case ID_BTN_UBAH: {
                    if (g_selected_real_idx < 0) {
                        MessageBoxA(hwnd, "Pilih barang pada tabel terlebih dahulu.", "Info", MB_ICONINFORMATION);
                        break;
                    }
                    int ok = 0;
                    Barang b = baca_form(&ok);
                    if (!ok) {
                        MessageBoxA(hwnd, "Lengkapi semua kolom barang.", "Validasi", MB_ICONWARNING);
                        break;
                    }
                    int res = ubah_barang(g_daftar, g_jumlah, g_selected_real_idx, b);
                    if (res == 1) {
                        simpan_data_txt(FILE_DATA, g_daftar, g_jumlah);
                        tampilkan_semua();
                        bersihkan_form();
                        set_status("Data barang diperbarui dan disimpan.");
                    } else if (res == -2) {
                        MessageBoxA(hwnd, "Kode barang bertabrakan dengan barang lain.", "Error", MB_ICONERROR);
                    }
                    break;
                }

                case ID_BTN_HAPUS: {
                    if (g_selected_real_idx < 0) {
                        MessageBoxA(hwnd, "Pilih barang pada tabel terlebih dahulu.", "Info", MB_ICONINFORMATION);
                        break;
                    }
                    if (MessageBoxA(hwnd, "Hapus barang terpilih?", "Konfirmasi", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                        hapus_barang(g_daftar, &g_jumlah, g_selected_real_idx);
                        simpan_data_txt(FILE_DATA, g_daftar, g_jumlah);
                        tampilkan_semua();
                        bersihkan_form();
                        set_status("Barang berhasil dihapus.");
                    }
                    break;
                }

                case ID_BTN_BERSIH:
                    bersihkan_form();
                    set_status("Form dibersihkan.");
                    break;

                case ID_BTN_BELI: {
                    if (g_selected_real_idx < 0) {
                        MessageBoxA(hwnd, "Pilih barang di tabel yang akan dibeli.", "Kasir", MB_ICONINFORMATION);
                        break;
                    }
                    char bufQty[16];
                    GetWindowTextA(hEditQty, bufQty, sizeof(bufQty));
                    int qty = atoi(bufQty);
                    int total = 0;
                    int res = proses_transaksi(g_daftar, g_jumlah, g_selected_real_idx, qty, &total);
                    if (res == 1) {
                        simpan_data_txt(FILE_DATA, g_daftar, g_jumlah);
                        catat_transaksi_txt(FILE_RIWAYAT, &g_daftar[g_selected_real_idx], qty, total);
                        tampilkan_semua();

                        char struk[256];
                        sprintf(struk, "Transaksi Berhasil!\n\nBarang: %s\nJumlah: %d\nTotal Bayar: Rp %d\n\nStok diperbarui & dicatat ke %s.",
                                g_daftar[g_selected_real_idx].nama, qty, total, FILE_RIWAYAT);
                        MessageBoxA(hwnd, struk, "Struk KasirKu", MB_ICONINFORMATION);
                        set_status("Transaksi selesai dan stok diperbarui.");
                    } else if (res == -2) {
                        MessageBoxA(hwnd, "Stok barang tidak mencukupi!", "Kasir", MB_ICONWARNING);
                    } else {
                        MessageBoxA(hwnd, "Jumlah beli harus lebih dari 0.", "Kasir", MB_ICONWARNING);
                    }
                    break;
                }

                case ID_BTN_SIMPAN:
                    if (simpan_data_txt(FILE_DATA, g_daftar, g_jumlah)) {
                        set_status("Seluruh data berhasil disimpan ke data_barang.txt.");
                    } else {
                        MessageBoxA(hwnd, "Gagal menulis data_barang.txt!", "Error", MB_ICONERROR);
                    }
                    break;

                case ID_BTN_MUAT:
                    g_jumlah = muat_data_txt(FILE_DATA, g_daftar, MAX_BARANG);
                    tampilkan_semua();
                    bersihkan_form();
                    set_status("Data dimuat ulang dari data_barang.txt.");
                    break;

                case ID_BTN_CARI: {
                    char keyword[64];
                    GetWindowTextA(hEditCari, keyword, sizeof(keyword));
                    int hasil[MAX_BARANG];
                    int n = linear_search_barang(g_daftar, g_jumlah, keyword, hasil, MAX_BARANG);
                    refresh_listview(hasil, n);
                    char msgBuf[128];
                    sprintf(msgBuf, "Linear Search \"%s\": ditemukan %d barang.", keyword, n);
                    set_status(msgBuf);
                    break;
                }

                case ID_BTN_RESET:
                    SetWindowTextA(hEditCari, "");
                    tampilkan_semua();
                    set_status("Menampilkan seluruh data barang.");
                    break;

                case ID_BTN_SORT_ASC:
                case ID_BTN_SORT_DESC: {
                    int asc = (id == ID_BTN_SORT_ASC) ? 1 : 0;
                    int fieldIdx = (int)SendMessageA(hComboSort, CB_GETCURSEL, 0, 0);
                    SortField field = (fieldIdx == 1) ? SORT_STOK : ((fieldIdx == 2) ? SORT_NAMA : SORT_HARGA);
                    int swaps = 0;
                    bubble_sort_barang(g_daftar, g_jumlah, field, asc, &swaps);
                    tampilkan_semua();
                    char msgBuf[128];
                    sprintf(msgBuf, "Bubble Sort (%s) selesai dengan %d pertukaran.", asc ? "Ascending" : "Descending", swaps);
                    set_status(msgBuf);
                    break;
                }
            }
            return 0;
        }

        case WM_DESTROY:
            DeleteObject(hFontUI);
            DeleteObject(hFontTitle);
            DeleteObject(hFontSub);
            DeleteObject(hBrushHeader);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    (void)hPrevInstance;
    (void)lpCmdLine;

    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_LISTVIEW_CLASSES | ICC_BAR_CLASSES;
    InitCommonControlsEx(&icex);

    WNDCLASSA wc;
    memset(&wc, 0, sizeof(wc));
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = "KasirKuWinClass";

    if (!RegisterClassA(&wc)) {
        return 1;
    }

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int winW = 980, winH = 650;
    int posX = (screenW - winW) / 2;
    int posY = (screenH - winH) / 2;

    HWND hwnd = CreateWindowExA(
        0, "KasirKuWinClass", "KasirKu - Aplikasi Inventaris & Kasir (C Win32 GUI)",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        posX, posY, winW, winH,
        NULL, NULL, hInstance, NULL
    );

    if (!hwnd) {
        return 1;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return (int)msg.wParam;
}
