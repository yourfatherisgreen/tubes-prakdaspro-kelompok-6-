#include <stdio.h>
#include "kereta.h"
// pemesanan tiket
// Membuat ID transaksi otomatis
int generateIDTransaksi(Transaksi t[], int jumlah) {
    if ((t == NULL && jumlah != 0) || !validCount(jumlah, MAX_TRANSAKSI)) {
        return -1;
    }
    if (jumlah == 0) {
        return 1;
    }

    int maxID = t[0].idTransaksi;
    if (maxID <= 0) {
        return -1;
    }
    for (int i = 1; i < jumlah; i++) {
        if (t[i].idTransaksi <= 0) {
            return -1;
        }
        if (t[i].idTransaksi > maxID) {
            maxID = t[i].idTransaksi;
        }
    }

    if (maxID == maxIntValue()) {
        return -1;
    }
    return maxID + 1;
}

// Memilih nomor kursi
void pilihKursi(Transaksi *t) {
    if (t == NULL) {
        printf("Data transaksi tidak valid.\n");
        return;
    }
    if (readText("Masukkan Nomor Kursi (contoh: A1) : ",
                 t->nomorKursi, sizeof(t->nomorKursi)) != 1) {
        t->nomorKursi[0] = '\0';
        return;
    }
    printf("Nomor kursi %s berhasil dipilih.\n", t->nomorKursi);
}

// Membuat transaksi pemesanan baru
void tambahTransaksi(
    Transaksi *t,
    int *jumlah,
    int idPenumpang,
    int idKereta,
    int jumlahTiket
) {
    Transaksi baru;
    int idBaru;
    if (t == NULL || jumlah == NULL || !validCount(*jumlah, MAX_TRANSAKSI) ||
        idPenumpang <= 0 || idKereta <= 0) {
        printf("Data pemesanan tidak valid.\n");
        return;
    }
    if (*jumlah >= MAX_TRANSAKSI) {
        printf("Data transaksi sudah penuh!\n");
        return;
    }

    if (jumlahTiket <= 0) {
        printf("Jumlah tiket harus lebih dari 0!\n");
        return;
    }

    if (jumlahTiket <= 0) {
        printf("Jumlah tiket harus lebih dari 0!\n");
        return;
    }

    idBaru = generateIDTransaksi(t, *jumlah);
    if (idBaru <= 0) {
        printf("ID transaksi tidak dapat dibuat.\n");
        return;
    }

    baru.idTransaksi = idBaru;
    baru.idPenumpang = idPenumpang;
    baru.idKereta = idKereta;
    baru.jumlahTiket = jumlahTiket;

    pilihKursi(&baru);
    if (baru.nomorKursi[0] == '\0') {
        printf("Pemesanan dibatalkan.\n");
        return;
    }
    do {
        if (readText("Masukkan Tanggal Pemesanan (DD-MM-YYYY) : ",
                     baru.tanggal, sizeof(baru.tanggal)) != 1) {
            printf("Pemesanan dibatalkan.\n");
            return;
        }
        if (!validDate(baru.tanggal)) {
            printf("Tanggal tidak valid. Gunakan tanggal kalender dengan format DD-MM-YYYY.\n");
        }
    } while (!validDate(baru.tanggal));

    baru.totalHarga = 0.0f;
    baru.jumlahBayar = 0.0f;
    baru.kembalian = 0.0f;
    baru.status = belumDibayar;

    t[*jumlah] = baru;
    (*jumlah)++;
    printf("Pemesanan tiket berhasil dibuat! ID Transaksi: %d\n", idBaru);
}

// Menampilkan seluruh transaksi
void tampilkanTransaksi(Transaksi t[], int jumlah) {
    if (t == NULL || !validCount(jumlah, MAX_TRANSAKSI)) {
        printf("Data transaksi tidak valid.\n");
        return;
    }
    if (jumlah == 0) {
        printf("Data transaksi masih kosong.\n");
        return;
    }

    printf("\n=== DATA TRANSAKSI PEMESANAN ===\n");
    for (int i = 0; i < jumlah; i++) {
        const char *statusText;
        if (t[i].status == belumDibayar) {
            statusText = "Belum Dibayar";
        } else if (t[i].status == sudahDibayar) {
            statusText = "Sudah Dibayar";
        } else {
            statusText = "Dibatalkan";
        }

        printf("%d. ID: %d | ID Penumpang: %d | ID Kereta: %d | Tiket: %d | Kursi: %s | Tanggal: %s | Total: %.2f | Status: %s\n",
               i + 1,
               t[i].idTransaksi,
               t[i].idPenumpang,
               t[i].idKereta,
               t[i].jumlahTiket,
               t[i].nomorKursi,
               t[i].tanggal,
               t[i].totalHarga,
               statusText);
    }
}

// Mencari transaksi berdasarkan ID (mengembalikan index, atau -1 jika tidak ketemu)
int cariTransaksi(Transaksi t[], int jumlah, int idTransaksi) {
    if (t == NULL || !validCount(jumlah, MAX_TRANSAKSI) || idTransaksi <= 0) {
        return -1;
    }
    for (int i = 0; i < jumlah; i++) {
        if (t[i].idTransaksi == idTransaksi) {
            return i;
        }
    }
    return -1;
}

// Menampilkan detail pemesanan
void detailTransaksi(Transaksi t[], int jumlah, int idTransaksi) {
    if (t == NULL || !validCount(jumlah, MAX_TRANSAKSI) || idTransaksi <= 0) {
        printf("Data transaksi tidak valid.\n");
        return;
    }
    int idx = cariTransaksi(t, jumlah, idTransaksi);
    if (idx == -1) {
        printf("Transaksi dengan ID %d tidak ditemukan.\n", idTransaksi);
        return;
    }

    const char *statusText;
    if (t[idx].status == belumDibayar) {
        statusText = "Belum Dibayar";
    } else if (t[idx].status == sudahDibayar) {
        statusText = "Sudah Dibayar";
    } else {
        statusText = "Dibatalkan";
    }

    printf("\n=== DETAIL TRANSAKSI ===\n");
    printf("ID Transaksi      : %d\n", t[idx].idTransaksi);
    printf("ID Penumpang      : %d\n", t[idx].idPenumpang);
    printf("ID Kereta         : %d\n", t[idx].idKereta);
    printf("Jumlah Tiket      : %d\n", t[idx].jumlahTiket);
    printf("Nomor Kursi       : %s\n", t[idx].nomorKursi);
    printf("Tanggal Pemesanan : %s\n", t[idx].tanggal);
    printf("Total Harga       : Rp %.2f\n", t[idx].totalHarga);
    printf("Jumlah Bayar      : Rp %.2f\n", t[idx].jumlahBayar);
    printf("Kembalian         : Rp %.2f\n", t[idx].kembalian);
    printf("Status Pembayaran : %s\n", statusText);
}

// Menyimpan transaksi ke file
void simpanTransaksi(Transaksi t[], int jumlah) {
    if ((t == NULL && jumlah != 0) || !validCount(jumlah, MAX_TRANSAKSI)) {
        printf("Data transaksi tidak valid dan tidak dapat disimpan.\n");
        return;
    }
    FILE *file = fopen("transaksi.txt", "w");
    if (file == NULL) {
        printf("Gagal membuka file untuk menyimpan data transaksi.\n");
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        fprintf(file, "%d|%d|%d|%d|%s|%.2f|%.2f|%.2f|%s|%d\n",
                t[i].idTransaksi,
                t[i].idPenumpang,
                t[i].idKereta,
                t[i].jumlahTiket,
                t[i].nomorKursi,
                t[i].totalHarga,
                t[i].jumlahBayar,
                t[i].kembalian,
                t[i].tanggal,
                (int)t[i].status);
    }

    fclose(file);
    printf("Data transaksi berhasil disimpan ke transaksi.txt.\n");
}

// Membaca transaksi dari file
void bacaTransaksi(Transaksi t[], int *jumlah) {
    if (t == NULL || jumlah == NULL) {
        printf("Data transaksi tidak valid.\n");
        return;
    }
    FILE *file = fopen("transaksi.txt", "r");
    if (file == NULL) {
        *jumlah = 0;
        return;
    }

    int statusTemp;
    *jumlah = 0;
    while (*jumlah < MAX_TRANSAKSI) {
        Transaksi baru;
        if (fscanf(file, "%d|%d|%d|%d|%19[^|]|%f|%f|%f|%19[^|]|%d\n",
                   &baru.idTransaksi, &baru.idPenumpang, &baru.idKereta,
                   &baru.jumlahTiket, baru.nomorKursi, &baru.totalHarga,
                   &baru.jumlahBayar, &baru.kembalian, baru.tanggal,
                   &statusTemp) != 10) {
            break;
        }
        baru.status = (StatusPembayaran)statusTemp;
        if (validTransaction(&baru) &&
            cariTransaksi(t, *jumlah, baru.idTransaksi) == -1) {
            t[*jumlah] = baru;
            (*jumlah)++;
        } else {
            printf("Data transaksi pada file tidak valid; baris dilewati.\n");
        }
    }

    fclose(file);
}

//status dan pencarian tiket
// Mencari transaksi berdasarkan ID
// Hasil: posisi (index) di array, atau -1 kalau tidak ketemu
int searchingTransaksi(Transaksi t[], int jumlah, int idTransaksi)
{
    for (int i = 0; i < jumlah; i++)
    {
        if (t[i].idTransaksi == idTransaksi)
        {
            return i;
        }
    }
    return -1;
}