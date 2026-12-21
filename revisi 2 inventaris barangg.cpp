#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Barang {
    int kode;
    char nama[50];
    int stok;
    float harga;
};

// Array of Struct
struct Barang daftarBarang[MAX];
int jumlahBarang = 0;

const char *namaFile = "barang.txt";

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
        fprintf(file, "%d|%s|%d|%.2f\n",
                daftarBarang[i].kode,
                daftarBarang[i].nama,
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
           fscanf(file, "%d|%49[^|]|%d|%f\n",
                  &daftarBarang[jumlahBarang].kode,
                  daftarBarang[jumlahBarang].nama,
                  &daftarBarang[jumlahBarang].stok,
                  &daftarBarang[jumlahBarang].harga) == 4) {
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
// CREATE - TAMBAH BARANG
// =================================
void tambahBarang() {
    int kode;

    if (jumlahBarang >= MAX) {
        printf("Data barang sudah penuh!\n");
        return;
    }

    printf("\n=== TAMBAH BARANG ===\n");

    printf("Masukkan kode barang: ");
    scanf("%d", &kode);

    if (cariBarang(kode) != -1) {
        printf("Kode barang sudah digunakan!\n");
        return;
    }

    daftarBarang[jumlahBarang].kode = kode;

    printf("Masukkan nama barang: ");
    scanf(" %49[^\n]", daftarBarang[jumlahBarang].nama);

    printf("Masukkan stok barang: ");
    scanf("%d", &daftarBarang[jumlahBarang].stok);

    printf("Masukkan harga barang: ");
    scanf("%f", &daftarBarang[jumlahBarang].harga);

    jumlahBarang++;

    simpanFile();

    printf("\nBarang berhasil ditambahkan!\n");
}

// =================================
// BUBBLE SORT
// Mengurutkan berdasarkan kode
// =================================
void bubbleSort() {
    struct Barang temp;
    int i, j;

    for (i = 0; i < jumlahBarang - 1; i++) {
        for (j = 0; j < jumlahBarang - i - 1; j++) {

            if (daftarBarang[j].kode >
                daftarBarang[j + 1].kode) {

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

    printf("\n=============== DAFTAR BARANG ===============\n");

    printf("%-10s %-20s %-10s %-15s\n",
           "Kode", "Nama", "Stok", "Harga");

    printf("---------------------------------------------\n");

    for (i = 0; i < jumlahBarang; i++) {
        printf("%-10d %-20s %-10d Rp%-14.2f\n",
               daftarBarang[i].kode,
               daftarBarang[i].nama,
               daftarBarang[i].stok,
               daftarBarang[i].harga);
    }

    printf("=============================================\n");

    simpanFile();
}

// =================================
// UPDATE - EDIT BARANG
// =================================
void editBarang() {
    int kode;
    int index;

    printf("\n=== EDIT BARANG ===\n");

    printf("Masukkan kode barang yang ingin diedit: ");
    scanf("%d", &kode);

    index = cariBarang(kode);

    if (index == -1) {
        printf("Barang tidak ditemukan!\n");
        return;
    }

    printf("\nData barang ditemukan!\n");

    printf("Nama baru: ");
    scanf(" %49[^\n]", daftarBarang[index].nama);

    printf("Stok baru: ");
    scanf("%d", &daftarBarang[index].stok);

    printf("Harga baru: ");
    scanf("%f", &daftarBarang[index].harga);

    simpanFile();

    printf("\nData barang berhasil diperbarui!\n");
}

// =================================
// DELETE - HAPUS BARANG
// =================================
void hapusBarang() {
    int kode;
    int index;
    int i;

    printf("\n=== HAPUS BARANG ===\n");

    printf("Masukkan kode barang yang ingin dihapus: ");
    scanf("%d", &kode);

    index = cariBarang(kode);

    if (index == -1) {
        printf("Barang tidak ditemukan!\n");
        return;
    }

    for (i = index; i < jumlahBarang - 1; i++) {
        daftarBarang[i] = daftarBarang[i + 1];
    }

    jumlahBarang--;

    simpanFile();

    printf("\nBarang berhasil dihapus!\n");
}

// =================================
// SEARCH - CARI BARANG
// =================================
void cariBarangMenu() {
    int kode;
    int index;

    printf("\n=== CARI BARANG ===\n");

    printf("Masukkan kode barang: ");
    scanf("%d", &kode);

    index = cariBarang(kode);

    if (index == -1) {
        printf("Barang tidak ditemukan!\n");
    } else {
        printf("\nBarang ditemukan!\n");
        printf("Kode  : %d\n", daftarBarang[index].kode);
        printf("Nama  : %s\n", daftarBarang[index].nama);
        printf("Stok  : %d\n", daftarBarang[index].stok);
        printf("Harga : Rp%.2f\n", daftarBarang[index].harga);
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
