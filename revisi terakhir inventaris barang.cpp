#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Barang {
    int kode;
    char nama[50];
    char size[10];
    int stok;
    float harga;
};

// Array of Struct
struct Barang daftarBarang[MAX];
int jumlahBarang = 0;

const char *namaFile = "data stok baju.txt";

// =================================
// FUNGSI MENYIMPAN DATA KE FILE
// =================================
void simpanFile() {
    FILE *file = fopen(namaFile, "w");
    int i;

    if (file == NULL) {
        printf("Gagal membuka file!\n");
        return;
    }

    for (i = 0; i < jumlahBarang; i++) {
        fprintf(file, "%d|%s|%s|%d|%.2f\n",
                daftarBarang[i].kode,
                daftarBarang[i].nama,
                daftarBarang[i].size,
                daftarBarang[i].stok,
                daftarBarang[i].harga);
    }

    fclose(file);
}

// =================================
// FUNGSI MEMBACA DATA DARI FILE
// =================================
void bacaFile() {
    FILE *file = fopen(namaFile, "r");

    if (file == NULL) {
        return;
    }

    jumlahBarang = 0;

    while (jumlahBarang < MAX &&
           fscanf(file, "%d|%49[^|]|%9[^|]|%d|%f\n",
                  &daftarBarang[jumlahBarang].kode,
                  daftarBarang[jumlahBarang].nama,
                  daftarBarang[jumlahBarang].size,
                  &daftarBarang[jumlahBarang].stok,
                  &daftarBarang[jumlahBarang].harga) == 5) {
        jumlahBarang++;
    }

    fclose(file);
}

// =================================
// LINEAR SEARCH
// Mencari barang berdasarkan kode
// =================================
int cariBarang(int kode) {
    int i;

    for (i = 0; i < jumlahBarang; i++) {
        if (daftarBarang[i].kode == kode) {
            return i;
        }
    }

    return -1;
}

// =================================
// MENCARI BARANG BERDASARKAN KODE DAN SIZE
// =================================
int cariBarangSize(int kode, char size[]) {
    int i;

    for (i = 0; i < jumlahBarang; i++) {
        if (daftarBarang[i].kode == kode &&
            strcmp(daftarBarang[i].size, size) == 0) {
            return i;
        }
    }

    return -1;
}

// =================================
// CREATE - TAMBAH BARANG
// Setiap barang memiliki size M, L, XL
// =================================
void tambahBarang() {
    int kode;
    int i;
    char *ukuran[3] = {"M", "L", "XL"};
    int stokUkuran[3];
    float harga;
    char namaBaru[50];

    if (jumlahBarang + 3 > MAX) {
        printf("Kapasitas data barang tidak mencukupi!\n");
        return;
    }

    printf("\n=== TAMBAH BARANG ===\n");

    printf("Masukkan kode barang: ");
    scanf("%d", &kode);

    if (cariBarang(kode) != -1) {
        printf("Kode barang sudah digunakan!\n");
        return;
    }

    printf("Masukkan nama barang: ");
    scanf(" %49[^\n]", daftarBarang[jumlahBarang].nama);

    printf("\nMasukkan stok masing-masing ukuran:\n");
    for (i = 0; i < 3; i++) {
        printf("Stok ukuran %s: ", ukuran[i]);
        scanf("%d", &stokUkuran[i]);
    }

    printf("Masukkan harga barang: ");
    scanf("%f", &harga);

    for (i = 0; i < 3; i++) {
        daftarBarang[jumlahBarang].kode = kode;
        strcpy(daftarBarang[jumlahBarang].nama, namaBaru);
        strcpy(daftarBarang[jumlahBarang].size, ukuran[i]);
        daftarBarang[jumlahBarang].stok = stokUkuran[i];
        daftarBarang[jumlahBarang].harga = harga;
        jumlahBarang++;
    }

    simpanFile();

    printf("\nBarang berhasil ditambahkan untuk ukuran M, L, dan XL!\n");
}

// =================================
// BUBBLE SORT
// Mengurutkan berdasarkan kode dan size
// =================================
void bubbleSort() {
    struct Barang temp;
    int i, j;

    for (i = 0; i < jumlahBarang - 1; i++) {
        for (j = 0; j < jumlahBarang - i - 1; j++) {

            if (daftarBarang[j].kode > daftarBarang[j + 1].kode ||
                (daftarBarang[j].kode == daftarBarang[j + 1].kode &&
                 strcmp(daftarBarang[j].size, daftarBarang[j + 1].size) > 0)) {

                temp = daftarBarang[j];
                daftarBarang[j] = daftarBarang[j + 1];
                daftarBarang[j + 1] = temp;
            }
        }
    }
}

// =================================
// READ - LIHAT BARANG
// =================================
void lihatBarang() {
    int i;

    if (jumlahBarang == 0) {
        printf("\nBelum ada data barang!\n");
        return;
    }

    bubbleSort();

    printf("\n========================== DAFTAR STOK BAJU ==========================\n");
    printf("%-10s %-20s %-10s %-10s %-15s\n",
           "Kode", "Nama Baju", "Size", "Stok", "Harga");
    printf("-----------------------------------------------------------------------\n");

    for (i = 0; i < jumlahBarang; i++) {
        printf("%-10d %-20s %-10s %-10d Rp%-14.2f\n",
               daftarBarang[i].kode,
               daftarBarang[i].nama,
               daftarBarang[i].size,
               daftarBarang[i].stok,
               daftarBarang[i].harga);
    }

    printf("=======================================================================\n");

    simpanFile();
}

// =================================
// UPDATE - EDIT BARANG
// Edit data berdasarkan kode dan ukuran
// =================================
void editBarang() {
    int kode;
    int index;
    char size[10];

    printf("\n=== EDIT BARANG ===\n");
    printf("Masukkan kode barang yang ingin diedit: ");
    scanf("%d", &kode);

    if (cariBarang(kode) == -1) {
        printf("Barang tidak ditemukan!\n");
        return;
    }

    printf("Masukkan size yang ingin diedit (M/L/XL): ");
    scanf(" %9s", size);

    index = cariBarangSize(kode, size);

    if (index == -1) {
        printf("Ukuran tidak ditemukan!\n");
        return;
    }

    printf("\nData barang ditemukan!\n");
    printf("Nama baru (ketik nama yang sama jika tidak ingin mengubah): ");
    scanf(" %49[^\n]", daftarBarang[index].nama);

    printf("Stok baru untuk size %s: ", size);
    scanf("%d", &daftarBarang[index].stok);

    printf("Harga baru: ");
    scanf("%f", &daftarBarang[index].harga);

    simpanFile();

    printf("\nData barang ukuran %s berhasil diperbarui!\n", size);
}

// =================================
// DELETE - HAPUS BARANG
// Bisa menghapus satu ukuran atau semua ukuran
// =================================
void hapusBarang() {
    int kode;
    int pilihan;
    int i;
    int ditemukan = 0;
    char size[10];

    printf("\n=== HAPUS BARANG ===\n");
    printf("Masukkan kode barang yang ingin dihapus: ");
    scanf("%d", &kode);

    if (cariBarang(kode) == -1) {
        printf("Barang tidak ditemukan!\n");
        return;
    }

    printf("1. Hapus satu ukuran saja\n");
    printf("2. Hapus seluruh ukuran barang\n");
    printf("Pilih: ");
    scanf("%d", &pilihan);

    if (pilihan == 1) {
        printf("Masukkan size yang ingin dihapus (M/L/XL): ");
        scanf(" %9s", size);

        for (i = 0; i < jumlahBarang; i++) {
            if (daftarBarang[i].kode == kode &&
                strcmp(daftarBarang[i].size, size) == 0) {
                ditemukan = 1;
                break;
            }
        }

        if (!ditemukan) {
            printf("Ukuran tidak ditemukan!\n");
            return;
        }

        for (; i < jumlahBarang - 1; i++) {
            daftarBarang[i] = daftarBarang[i + 1];
        }
        jumlahBarang--;

        printf("\nUkuran %s berhasil dihapus!\n", size);

    } else if (pilihan == 2) {
        i = 0;
        while (i < jumlahBarang) {
            if (daftarBarang[i].kode == kode) {
                int j;
                for (j = i; j < jumlahBarang - 1; j++) {
                    daftarBarang[j] = daftarBarang[j + 1];
                }
                jumlahBarang--;
                ditemukan = 1;
            } else {
                i++;
            }
        }

        printf("\nSeluruh data barang berhasil dihapus!\n");
    } else {
        printf("Pilihan tidak valid!\n");
        return;
    }

    simpanFile();
}

// =================================
// SEARCH - CARI BARANG
// Menampilkan seluruh ukuran berdasarkan kode
// =================================
void cariBarangMenu() {
    int kode;
    int i;
    int ditemukan = 0;

    printf("\n=== CARI BARANG ===\n");
    printf("Masukkan kode barang: ");
    scanf("%d", &kode);

    for (i = 0; i < jumlahBarang; i++) {
        if (daftarBarang[i].kode == kode) {
            if (!ditemukan) {
                printf("\nBarang ditemukan!\n");
                printf("%-10s %-20s %-10s %-10s %-15s\n",
                       "Kode", "Nama Baju", "Size", "Stok", "Harga");
                printf("-----------------------------------------------------------------------\n");
            }

            printf("%-10d %-20s %-10s %-10d Rp%-14.2f\n",
                   daftarBarang[i].kode,
                   daftarBarang[i].nama,
                   daftarBarang[i].size,
                   daftarBarang[i].stok,
                   daftarBarang[i].harga);
            ditemukan = 1;
        }
    }

    if (!ditemukan) {
        printf("Barang tidak ditemukan!\n");
    }
}

// =================================
// PROGRAM UTAMA
// =================================
int main() {
    int pilihan;

    bacaFile();

    do {
        printf("\n================================\n");
        printf("      DATA STOK BAJU UNIQMEN       \n");
        printf("================================\n");
        printf("1. Tambah Barang\n");
        printf("2. Lihat Barang\n");
        printf("3. Edit Barang\n");
        printf("4. Hapus Barang\n");
        printf("5. Cari Barang\n");
        printf("0. Keluar\n");
        printf("================================\n");

        printf("Masukkan pilihan: ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1:
                tambahBarang();
                break;

            case 2:
                lihatBarang();
                break;

            case 3:
                editBarang();
                break;

            case 4:
                hapusBarang();
                break;

            case 5:
                cariBarangMenu();
                break;

            case 0:
                simpanFile();
                printf("\nProgram selesai. Terima kasih!\n");
                break;

            default:
                printf("\nPilihan tidak valid!\n");
        }

    } while (pilihan != 0);

    return 0;
}
