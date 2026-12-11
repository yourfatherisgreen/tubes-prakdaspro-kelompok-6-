# Sistem Pemesanan Tiket Kereta

Aplikasi berbasis konsol (CLI) dalam bahasa C untuk mengelola operasional pemesanan tiket kereta api, mulai dari manajemen data penumpang, jadwal perjalanan, pemilihan kursi, hingga pemrosesan transaksi pembayaran dengan penyimpanan data persisten.

> **Tugas Besar** — Mata Kuliah Praktikum Dasar Pemrograman (Kelompok 6)

---

## Anggota Kelompok

| No | Nama Lengkap | NIM |
| :-: | :--- | :--- |
| 1 | Muhammad Azmi Rahman Nasution | `261402072` |
| 2 | Syifa Syakhira Villiani | `261402082` |
| 3 | Olivia Rebecca Sry Rezeki Pardede | `261402119` |
| 4 | Raditya Marlifal | `261402136` |
| 5 | Olivia Nadinta Br Sitohang | `261402060` |
| 6 | Samuel Febriandi Damanik | `261402076` |

---

## Deskripsi & Fitur Utama

Program ini dirancang untuk menyelesaikan masalah pencatatan reservasi tiket kereta secara terstruktur agar data tidak hilang setelah aplikasi ditutup. Seluruh data disimpan dalam file teks berformat *pipe-delimited* (`|`).

### Fitur Utama:
* **Manajemen Data Penumpang (`CRUD`)**: Tambah, lihat, cari berdasarkan ID, ubah, dan hapus data penumpang.
* **Manajemen Jadwal Kereta (`CRUD`)**: Kelola daftar kereta, rute tujuan, jam keberangkatan, harga tiket, serta kapasitas kursi.
* **Transaksi & Pemesanan**: Buat pemesanan baru, pilih nomor kursi, hitung total harga otomatis, dan cetak detail/struk transaksi.
* **Pembayaran & Status**: Proses pembayaran, hitung kembalian, ubah status (`Belum Dibayar`, `Sudah Dibayar`, `Dibatalkan`), filter berdasarkan status, serta pengurutan transaksi (*Bubble Sort*).
* **Validasi Input Ketat**: Pengecekan tipe data numerik, batas karakter, format waktu (`HH:MM`), format tanggal kalender (`DD-MM-YYYY`), serta pencegahan karakter pemisah (`|`).
* **Persistensi Data**: Otomatis memuat dan menyimpan data ke dalam `penumpang.txt`, `kereta.txt`, dan `transaksi.txt`.

---

## Alur Kerja Program

1. **Inisialisasi**: Program otomatis membaca data dari `penumpang.txt`, `kereta.txt`, dan `transaksi.txt` saat dijalankan.
2. **Menu Utama**:
   * `1.` Kelola Penumpang
   * `2.` Kelola Jadwal Kereta
   * `3.` Kelola Transaksi & Pembayaran
   * `4.` Simpan Semua Data
   * `5.` Keluar
3. **Pemrosesan**: Pengguna melakukan operasi manajemen data atau transaksi melalui sub-menu yang tersedia.
4. **Penyimpanan Akhir**: Saat memilih opsi **Simpan** atau **Keluar**, seluruh perubahan array di memori ditulis ulang ke masing-masing file `.txt`.

---

## Struktur Folder

```text
├── main.c              # Entry point dan navigasi menu utama
├── kereta.h            # Header file (struct, enum, konstanta, dan prototipe fungsi)
├── penumpang.c         # Modul CRUD dan file handling data penumpang
├── functionKereta.c    # Modul CRUD dan file handling jadwal kereta
├── transaksi.c         # Modul pemesanan, pemilihan kursi, dan pencarian transaksi
├── status.c            # Modul kalkulasi harga, pembayaran, struk, dan sorting
├── validation.c        # Modul sanitasi dan validasi input pengguna
├── penumpang.txt       # Database teks data penumpang
├── kereta.txt          # Database teks jadwal kereta
└── transaksi.txt       # Database teks riwayat transaksi

## Cara Compile Program
* `1.` gcc main.c penumpang.c functionKereta.c transaksi.c status.c validation.c -Wall -Wextra -std=c11 -o program.exe
* `2.` ./program.exe
---