# 📦 Program Manajemen Data Barang (C)

Program berbasis konsol (*CLI*) sederhana yang dibuat menggunakan bahasa pemrograman **C** untuk mengelola data inventaris barang. Program ini mendukung operasi **CRUD** (*Create, Read, Update, Delete*), pencarian data, pengurutan otomatis, serta penyimpanan data permanen menggunakan file teks (`barang.txt`).

---

## ✨ Fitur Utama

- **Tambah Barang (Create):** Menambahkan data barang baru (Kode, Nama, Stok, dan Harga) dengan validasi agar tidak ada kode barang yang duplikat.
- **Lihat Barang (Read):** Menampilkan seluruh daftar barang dalam format tabel yang rapi. Data otomatis diurutkan berdasarkan **Kode Barang** menggunakan algoritma *Bubble Sort*.
- **Edit Barang (Update):** Memperbarui informasi nama, stok, dan harga barang berdasarkan kode barang.
- **Hapus Barang (Delete):** Menghapus data barang dari sistem berdasarkan kode barang.
- **Cari Barang (Search):** Mencari detail barang secara cepat berdasarkan kode barang menggunakan algoritma *Linear Search*.
- **Penyimpanan File (Persistence):** Semua perubahan data akan otomatis disimpan ke dalam file `barang.txt` dan dimuat kembali saat program dijalankan.

---

## 🛠️ Teknologi & Konsep yang Digunakan

- **Bahasa:** C
- **Struktur Data:** `struct` & Array of Struct (maksimal 100 data barang)
- **Algoritma:**
  - *Bubble Sort* (Pengurutan berdasarkan kode barang secara *ascending*)
  - *Linear Search* (Pencarian berdasarkan kode barang)
- **File I/O:** Membaca dan menulis file eksternal dengan format delimiter pipa (`|`)

---

## 📋 Prasyarat

Sebelum menjalankan program, pastikan Anda sudah menginstal compiler C seperti **GCC** (GNU Compiler Collection) di komputer Anda.

---

## 🚀 Cara Menjalankan Program

1. **Clone repositori ini** (atau unduh file `barang.c`):
   ```bash
   git clone https://github.com/username/nama-repositori.git
   cd nama-repositori
   ```

2. **Kompilasi kode program:**
   ```bash
   gcc barang.c -o barang
   ```

3. **Jalankan program:**
   - **Linux / macOS:**
     ```bash
     ./barang
     ```
   - **Windows (CMD / PowerShell):**
     ```bash
     barang.exe
     ```

---

## 🖥️ Tampilan Menu Program

```text
================================
      PROGRAM DATA BARANG       
================================
1. Tambah Barang
2. Lihat Barang
3. Edit Barang
4. Hapus Barang
5. Cari Barang
0. Keluar
================================
Masukkan pilihan: 
```

---

## 📁 Format Penyimpanan Data (`barang.txt`)

Program ini secara otomatis membuat dan membaca file `barang.txt` di direktori yang sama dengan format penyimpanan sebagai berikut:

```text
kode|nama|stok|harga
```

**Contoh isi `barang.txt`:**
```text
101|Buku Tulis|50|5000.00
102|Pulpen Hitam|100|3000.00
```

---

## 📝 Lisensi

Proyek ini dibuat untuk tujuan pembelajaran dan bebas digunakan atau dimodifikasi.