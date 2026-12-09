#include <stdio.h>
#include <string.h>
#include "kereta.h"

// ==========================================
// LAPORAN DAN RIWAYAT PEMESANAN
// ==========================================

// Menampilkan seluruh riwayat transaksi
void tampilkanRiwayat(Transaksi t[], int jumlah) {
    if (jumlah == 0) {
        printf("\n========================================\n");
        printf("           RIWAYAT TRANSAKSI            \n");
        printf("========================================\n");
        printf("        Belum ada riwayat transaksi     \n");
        printf("========================================\n");
        return;
    }

    printf("\n========================================\n");
    printf("           RIWAYAT TRANSAKSI            \n");
    printf("========================================\n");
    printf("%-5s | %-12s | %-15s | %-13s | %-10s\n",
           "ID", "Tanggal", "Total Bayar", "Status", "ID Psg");
    printf("----------------------------------------------------\n");

    for (int i = 0; i < jumlah; i++) {
        const char *statusText;
        switch (t[i].status) {
            case belumDibayar:  statusText = "Belum Dibayar"; break;
            case sudahDibayar:  statusText = "Sudah Dibayar"; break;
            case dibatalkan:    statusText = "Dibatalkan"; break;
            default:            statusText = "Tidak Diketahui"; break;
        }

        printf("%-5d | %-12s | Rp%12.2f | %-13s | %-10d\n",
               t[i].idTransaksi,
               t[i].tanggal,
               t[i].totalHarga,
               statusText,
               t[i].idPenumpang);
    }
    printf("========================================\n");
    printf("Jumlah total: %d transaksi\n", jumlah);
    printf("========================================\n");
}

// Menghitung total pendapatan — HANYA yang SUDAH DIBAYAR
float hitungPendapatan(Transaksi t[], int jumlah) {
    float total = 0.0f;
    for (int i = 0; i < jumlah; i++) {
        if (t[i].status == sudahDibayar) {
            total += t[i].totalHarga;
        }
    }
    return total;
}

// Menghitung jumlah SELURUH transaksi
int hitungJumlahTransaksi(Transaksi t[], int jumlah) {
    return jumlah;
}

// Menghitung jumlah transaksi berdasarkan status tertentu
int hitungTransaksiStatus(Transaksi t[], int jumlah, int status) {
    int hitung = 0;
    for (int i = 0; i < jumlah; i++) {
        if (t[i].status == status) {
            hitung++;
        }
    }
    return hitung;
}

// Menampilkan laporan ringkas pendapatan
void tampilkanLaporan(Transaksi t[], int jumlah) {
    int totalSemua  = hitungJumlahTransaksi(t, jumlah);
    int belum       = hitungTransaksiStatus(t, jumlah, belumDibayar);
    int sudah       = hitungTransaksiStatus(t, jumlah, sudahDibayar);
    int batal      = hitungTransaksiStatus(t, jumlah, dibatalkan);
    float pendapatan = hitungPendapatan(t, jumlah);

    printf("\n==================================================\n");
    printf("             LAPORAN PENDAPATAN                   \n");
    printf("==================================================\n");
    printf("Jumlah Seluruh Transaksi   : %d\n", totalSemua);
    printf("  • Belum Dibayar          : %d\n", belum);
    printf("  • Sudah Dibayar          : %d\n", sudah);
    printf("  • Dibatalkan             : %d\n", batal);
    printf("--------------------------------------------------\n");
    printf("TOTAL PENDAPATAN BERSIH    : Rp %.2f\n", pendapatan);
    printf("==================================================\n");
}

// Menampilkan transaksi pada tanggal tertentu
void laporanBerdasarkanTanggal(Transaksi t[], int jumlah, char tanggal[]) {
    printf("\n==================================================\n");
    printf("       LAPORAN TRANSAKSI TANGGAL: %-15s \n", tanggal);
    printf("==================================================\n");
    printf("%-5s | %-10s | %-15s | %-13s\n",
           "ID", "ID Kereta", "Total", "Status");
    printf("-----------------------------------------\n");

    int ditemukan = 0;
    float totalHari = 0.0f;

    for (int i = 0; i < jumlah; i++) {
        if (strcmp(t[i].tanggal, tanggal) == 0) {
            ditemukan++;
            const char *statusText;

            switch (t[i].status) {
                case belumDibayar:
                    statusText = "Belum Dibayar";
                    break;
                case sudahDibayar:
                    statusText = "Sudah Dibayar";
                    totalHari += t[i].totalHarga;
                    break;
                case dibatalkan:
                    statusText = "Dibatalkan";
                    break;
                default:
                    statusText = "Tidak Diketahui";
                    break;
            }

            printf("%-5d | ID K: %-6d | Rp%12.2f | %-13s\n",
                   t[i].idTransaksi,
                   t[i].idKereta,
                   t[i].totalHarga,
                   statusText);
        }
    }

    printf("-----------------------------------------\n");
    if (ditemukan == 0) {
        printf("     Tidak ada transaksi pada tanggal ini      \n");
    } else {
        printf("Jumlah Transaksi : %d\n", ditemukan);
        printf("Total Pendapatan : Rp %.2f\n", totalHari);
    }
    printf("==================================================\n");
}
