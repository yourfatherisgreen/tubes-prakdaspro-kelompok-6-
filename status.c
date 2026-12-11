#include <stdio.h>
#include "kereta.h"
// Mengubah status transaksi
// statusBaru: 0 = belum dibayar, 1 = sudah dibayar, 2 = dibatalkan
void ubahStatus(Transaksi t[], int jumlah, int idTransaksi, int statusBaru)
{
    if (statusBaru < 0 || statusBaru > 2)
    {
        printf("Status baru tidak valid!\n");
        return;
    }
 
    int idx = searchingTransaksi(t, jumlah, idTransaksi);
    if (idx == -1)
    {
        printf("Transaksi dengan ID %d tidak ditemukan.\n", idTransaksi);
        return;
    }
 
    t[idx].status = (StatusPembayaran)statusBaru;
    printf("Status transaksi ID %d berhasil diubah.\n", idTransaksi);
}
 
// Menampilkan transaksi yang statusnya sama dengan "status"
void tampilkanBerdasarkanStatus(Transaksi t[], int jumlah, int status)
{
    int ditemukan = 0;
 
    for (int i = 0; i < jumlah; i++)
    {
        if (t[i].status == status)
        {
            printf("ID: %d | Penumpang: %d | Kereta: %d | Tiket: %d | Total: %.2f\n",
                   t[i].idTransaksi,
                   t[i].idPenumpang,
                   t[i].idKereta,
                   t[i].jumlahTiket,
                   t[i].totalHarga);
            ditemukan++;
        }
    }
 
    if (ditemukan == 0)
    {
        printf("Tidak ada transaksi dengan status tersebut.\n");
    }
}
 
// Mengurutkan transaksi berdasarkan ID dari kecil ke besar (bubble sort)
void sortingTransaksi(Transaksi t[], int jumlah)
{
    Transaksi temp;
 
    for (int i = 0; i < jumlah - 1; i++)
    {
        for (int j = 0; j < jumlah - i - 1; j++)
        {
            if (t[j].idTransaksi > t[j + 1].idTransaksi)
            {
                temp = t[j];
                t[j] = t[j + 1];
                t[j + 1] = temp;
            }
        }
    }
}
 
// Menampilkan tiket yang belum dibayar
void tampilkanTiketBelumDibayar(Transaksi t[], int jumlah)
{
    tampilkanBerdasarkanStatus(t, jumlah, belumDibayar);
}
// Menghitung total harga tiket
float hitungTotal(float hargaTiket, int jumlahTiket) {
    return hargaTiket * jumlahTiket;
}

// Menghitung uang kembalian
float hitungKembalian(float totalHarga, float jumlahBayar) {
    return jumlahBayar - totalHarga;
}

// Memproses pembayaran tiket
void prosesPembayaran(Transaksi *t, float jumlahBayar) {

    while (jumlahBayar < t->totalHarga) {

        printf("\nPembayaran tidak mencukupi!\n");
        printf("Total harga tiket : Rp%.0f\n", t->totalHarga);
        printf("Masukkan ulang pembayaran: Rp");

        if (scanf("%f", &jumlahBayar) != 1) {
            printf("Input harus berupa angka!\n");

            int c;
            while ((c = getchar()) != '\n' && c != EOF);

            jumlahBayar = 0;
        }
    }

    // Menyimpan pembayaran
    t->jumlahBayar = jumlahBayar;

    // Menghitung kembalian
    t->kembalian = hitungKembalian(
        t->totalHarga,
        t->jumlahBayar
    );

    // Mengubah status pembayaran
    t->status = sudahDibayar;

    printf("\nPembayaran berhasil!\n");
}

// Menampilkan struk pembayaran
void tampilkanStruk(Transaksi t, Penumpang p, JadwalKereta k) {

    printf("\n====================================\n");
    printf("          STRUK PEMBAYARAN          \n");
    printf("====================================\n");

    printf("ID Transaksi   : %d\n", t.idTransaksi);
    printf("Nama Penumpang : %s\n", p.nama);
    printf("Nama Kereta    : %s\n", k.namaKereta);
    printf("Tujuan         : %s\n", k.tujuan);
    printf("Jumlah Tiket   : %d\n", t.jumlahTiket);
    printf("Nomor Kursi    : %s\n", t.nomorKursi);

    printf("------------------------------------\n");

    printf("Total Harga    : Rp%.0f\n", t.totalHarga);
    printf("Jumlah Bayar   : Rp%.0f\n", t.jumlahBayar);
    printf("Kembalian      : Rp%.0f\n", t.kembalian);

    printf("------------------------------------\n");

    if (t.status == sudahDibayar) {
        printf("Status         : LUNAS\n");
    } 
    if (t.status == dibatalkan) {
        printf("Status         : DIBATALKAN\n");
    }
    else {
        printf("Status         : BELUM DIBAYAR\n");
    }

    printf("====================================\n");
}
