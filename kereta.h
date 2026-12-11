#ifndef KERETA_H
#define KERETA_H

#define MAX_PENUMPANG 100
#define MAX_KERETA 20
#define MAX_TRANSAKSI 500

// ==========================================
// STRUKTUR DATA
// ==========================================

// DATA PENUMPANG
typedef struct
{
    int idPenumpang;
    char nama[50];
    char noIdentitas[30];
    char noHP[20];
} Penumpang;


// DATA KERETA
typedef struct
{
    int idKereta;
    char namaKereta[50];
    char tujuan[50];
    char jamKeberangkatan[20];
    float hargaTiket;
    int kapasitas;
} JadwalKereta;


// STATUS PEMBAYARAN
typedef enum
{
    belumDibayar = 0,
    sudahDibayar,
    dibatalkan
} StatusPembayaran;


// DATA TRANSAKSI / PEMESANAN
typedef struct
{
    int idTransaksi;
    int idPenumpang;
    int idKereta;
    int jumlahTiket;
    char nomorKursi[20];
    float totalHarga;
    float jumlahBayar;
    float kembalian;
    char tanggal[20];
    StatusPembayaran status;
} Transaksi;


// ==========================================
// DAFTAR FUNCTION
// ==========================================


// ANGGOTA 1 : AZMI
// DATA PENUMPANG

// Menambahkan penumpang baru
void tambahPenumpang(Penumpang *p, int *jumlah);

// Menampilkan seluruh data penumpang
void tampilkanPenumpang(Penumpang p[], int jumlah);

// Mencari penumpang berdasarkan ID
int cariPenumpang(Penumpang p[], int jumlah, int idPenumpang);

// Mengubah data penumpang
void ubahPenumpang(Penumpang p[], int jumlah, int idPenumpang);

// Menghapus data penumpang
void hapusPenumpang(Penumpang p[], int *jumlah, int idPenumpang);

// Menyimpan data penumpang ke file
void simpanPenumpang(Penumpang p[], int jumlah);

// Membaca data penumpang dari file
void bacaPenumpang(Penumpang p[], int *jumlah);


// SAMPAI SINI


// ANGGOTA 2 : OLIVIA
// DATA JADWAL DAN KERETA

// Menambahkan jadwal kereta
void tambahKereta(JadwalKereta *k, int *jumlah);

// Menampilkan seluruh jadwal kereta
void tampilkanKereta(JadwalKereta k[], int jumlah);

// Mencari kereta berdasarkan ID
int cariKereta(JadwalKereta k[], int jumlah, int idKereta);

// Mengubah informasi kereta
void ubahKereta(JadwalKereta k[], int jumlah, int idKereta);

// Menghapus data kereta
void hapusKereta(JadwalKereta k[], int *jumlah, int idKereta);

// Menyimpan jadwal kereta ke file
void simpanKereta(JadwalKereta k[], int jumlah);

// Membaca jadwal kereta dari file
void bacaKereta(JadwalKereta k[], int *jumlah);


// SAMPAI SINI


// ANGGOTA 3 : SAMUEL
// PEMESANAN TIKET

// Membuat transaksi pemesanan baru
void tambahTransaksi(
    Transaksi *t,
    int *jumlah,
    int idPenumpang,
    int idKereta,
    int jumlahTiket
);

// Menampilkan seluruh transaksi
void tampilkanTransaksi(Transaksi t[], int jumlah);

// Mencari transaksi berdasarkan ID
int cariTransaksi(Transaksi t[], int jumlah, int idTransaksi);

// Membuat ID transaksi otomatis
int generateIDTransaksi(Transaksi t[], int jumlah);

// Memilih nomor kursi
void pilihKursi(Transaksi *t);

// Menampilkan detail pemesanan
void detailTransaksi(Transaksi t[], int jumlah, int idTransaksi);

// Menyimpan transaksi ke file
void simpanTransaksi(Transaksi t[], int jumlah);

// Membaca transaksi dari file
void bacaTransaksi(Transaksi t[], int *jumlah);


// SAMPAI SINI


// ANGGOTA 4 : OLIVIA REBECCA
// PEMBAYARAN TIKET

// Menghitung total harga tiket
float hitungTotal(float hargaTiket, int jumlahTiket);

// Memproses pembayaran tiket
void prosesPembayaran(
    Transaksi *t,
    float jumlahBayar
);

// Menghitung kembalian
float hitungKembalian(float totalHarga, float jumlahBayar);

// Menampilkan struk pembayaran
void tampilkanStruk(
    Transaksi t,
    Penumpang p,
    JadwalKereta k
);


// SAMPAI SINI


// ANGGOTA 5 : SIPAAA
// STATUS DAN PENCARIAN TIKET

// Mengubah status transaksi
void ubahStatus(
    Transaksi t[],
    int jumlah,
    int idTransaksi,
    int statusBaru
);

// Menampilkan transaksi berdasarkan status
void tampilkanBerdasarkanStatus(
    Transaksi t[],
    int jumlah,
    int status
);

// Mengurutkan transaksi berdasarkan ID
void sortingTransaksi(Transaksi t[], int jumlah);

// Mencari transaksi berdasarkan ID
int searchingTransaksi(
    Transaksi t[],
    int jumlah,
    int idTransaksi
);

// Menampilkan tiket yang belum dibayar
void tampilkanTiketBelumDibayar(Transaksi t[], int jumlah);


// SAMPAI SINI


// ANGGOTA 6 : RADITYA
// LAPORAN DAN RIWAYAT PEMESANAN

// Menampilkan seluruh riwayat transaksi
void tampilkanRiwayat(Transaksi t[], int jumlah);

// Menghitung total pendapatan
float hitungPendapatan(Transaksi t[], int jumlah);

// Menghitung jumlah seluruh transaksi
int hitungJumlahTransaksi(Transaksi t[], int jumlah);

// Menghitung jumlah transaksi berdasarkan status
int hitungTransaksiStatus(
    Transaksi t[],
    int jumlah,
    int status
);

// Menampilkan laporan pendapatan
void tampilkanLaporan(Transaksi t[], int jumlah);

// Menampilkan laporan berdasarkan tanggal
void laporanBerdasarkanTanggal(
    Transaksi t[],
    int jumlah,
    char tanggal[]
);


// SAMPAI SINI


// VALIDASI DATA

int validCount(int jumlah, int batas);
int maxIntValue(void);
int readLine(const char *prompt, char *buffer, int size);
int readText(const char *prompt, char *buffer, int size);
int readInt(const char *prompt, int *value);
int readMoney(const char *prompt, float *value);
int validTime(const char *time);
int validDate(const char *date);
int validStatus(int status);
int validMoney(float value);
int validPassenger(const Penumpang *p);
int validTrain(const JadwalKereta *k);
int validTransaction(const Transaksi *t);


// SAMPAI SINI

#endif