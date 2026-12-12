
#include <stdio.h>
#include "kereta.h"

// Mengubah status transaksi
// 0 = belum dibayar
// 1 = sudah dibayar
// 2 = dibatalkan

void ubahStatus(Transaksi t[], int jumlah, int idTransaksi, int statusBaru)
{
    int idx;

    if (t == NULL || !validCount(jumlah, MAX_TRANSAKSI) ||
        idTransaksi <= 0)
    {
        printf("Data transaksi tidak valid.\n");
        return;
    }

    if (!validStatus(statusBaru))
    {
        printf("Status baru tidak valid!\n");
        return;
    }

    idx = cariTransaksi(t, jumlah, idTransaksi);

    if (idx == -1)
    {
        printf("Transaksi tidak ditemukan.\n");
        return;
    }

    if (t[idx].status == dibatalkan)
    {
        printf("Transaksi yang sudah dibatalkan tidak dapat diubah.\n");
        return;
    }

    if (t[idx].status == sudahDibayar &&
        statusBaru != sudahDibayar)
    {
        printf("Transaksi yang sudah lunas tidak dapat diubah.\n");
        return;
    }

    if (statusBaru == sudahDibayar)
    {
        if (!validMoney(t[idx].totalHarga) ||
            t[idx].totalHarga <= 0 ||
            !validMoney(t[idx].jumlahBayar) ||
            t[idx].jumlahBayar < t[idx].totalHarga)
        {
            printf("Pembayaran belum mencukupi.\n");
            return;
        }
    }

    if (statusBaru == belumDibayar)
    {
        t[idx].jumlahBayar = 0;
        t[idx].kembalian = 0;
    }

    t[idx].status = (StatusPembayaran)statusBaru;

    printf("Status transaksi berhasil diubah.\n");
}


// Menampilkan transaksi berdasarkan status
void tampilkanBerdasarkanStatus(Transaksi t[], int jumlah, int status)
{
    int ditemukan = 0;

    if (t == NULL || !validCount(jumlah, MAX_TRANSAKSI))
    {
        printf("Data transaksi tidak valid.\n");
        return;
    }

    if (!validStatus(status))
    {
        printf("Status tidak valid!\n");
        return;
    }

    if (jumlah == 0)
    {
        printf("Data transaksi masih kosong.\n");
        return;
    }

    for (int i = 0; i < jumlah; i++)
    {
        if (t[i].status == (StatusPembayaran)status)
        {
            printf("ID: %d | Penumpang: %d | Kereta: %d | Tiket: %d | Total: Rp%.2f\n",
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


// Menampilkan tiket yang belum dibayar
void tampilkanTiketBelumDibayar(Transaksi t[], int jumlah)
{
    tampilkanBerdasarkanStatus(t, jumlah, belumDibayar);
}


// Menghitung total harga tiket
float hitungTotal(float hargaTiket, int jumlahTiket)
{
    float total;

    if (!validMoney(hargaTiket) ||
        hargaTiket <= 0 ||
        jumlahTiket <= 0)
    {
        return 0.0f;
    }

    total = hargaTiket * jumlahTiket;

    if (!validMoney(total))
    {
        return 0.0f;
    }

    return total;
}


// Menghitung uang kembalian
float hitungKembalian(float totalHarga, float jumlahBayar)
{
    if (!validMoney(totalHarga) ||
        !validMoney(jumlahBayar) ||
        jumlahBayar < totalHarga)
    {
        return 0.0f;
    }

    return jumlahBayar - totalHarga;
}


// Memproses pembayaran tiket
void prosesPembayaran(Transaksi *t, float jumlahBayar)
{
    int ch;

    if (t == NULL)
    {
        printf("Data transaksi tidak valid.\n");
        return;
    }

    if (!validMoney(t->totalHarga) || t->totalHarga <= 0)
    {
        printf("Total harga tidak valid.\n");
        return;
    }

    if (!validStatus(t->status))
    {
        printf("Status transaksi tidak valid.\n");
        return;
    }

    if (t->status == sudahDibayar)
    {
        printf("Transaksi ini sudah dibayar.\n");
        return;
    }

    if (t->status == dibatalkan)
    {
        printf("Transaksi dibatalkan dan tidak dapat dibayar.\n");
        return;
    }

    // Mengulang input jika pembayaran belum mencukupi
    while (!validMoney(jumlahBayar) ||
           jumlahBayar < t->totalHarga)
    {
        if (!validMoney(jumlahBayar))
        {
            printf("Jumlah pembayaran tidak valid.\n");
        }
        else
        {
            printf("Pembayaran tidak mencukupi!\n");
        }

        printf("Total harga tiket : Rp%.2f\n", t->totalHarga);
        printf("Masukkan ulang pembayaran: Rp");

        if (scanf("%f", &jumlahBayar) != 1)
        {
            printf("Input harus berupa angka!\n");

            // Membersihkan input yang salah
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            if (ch == EOF)
            {
                printf("Input pembayaran dihentikan.\n");
                return;
            }

            jumlahBayar = -1.0f;
        }
    }

    // Menyimpan jumlah pembayaran
    t->jumlahBayar = jumlahBayar;

    // Menghitung kembalian
    t->kembalian = hitungKembalian(
        t->totalHarga,
        jumlahBayar
    );

    // Mengubah status menjadi sudah dibayar
    t->status = sudahDibayar;

    printf("\nPembayaran berhasil!\n");
}


// Menampilkan struk pembayaran
void tampilkanStruk(Transaksi t, Penumpang p, JadwalKereta k)
{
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

    printf("Total Harga    : Rp%.2f\n", t.totalHarga);
    printf("Jumlah Bayar   : Rp%.2f\n", t.jumlahBayar);
    printf("Kembalian      : Rp%.2f\n", t.kembalian);

    printf("------------------------------------\n");

    if (t.status == sudahDibayar)
    {
        printf("Status         : LUNAS\n");
    }
    else if (t.status == dibatalkan)
    {
        printf("Status         : DIBATALKAN\n");
    }
    else if (t.status == belumDibayar)
    {
        printf("Status         : BELUM DIBAYAR\n");
    }
    else
    {
        printf("Status         : TIDAK DIKENAL\n");
    }

    printf("====================================\n");
}
