#include <stdio.h>
#include "kereta.h"

// Menambahkan jadwal kereta baru
void tambahKereta(JadwalKereta *k, int *jumlah) {
    JadwalKereta baru;
    int idBaru;
    if (k == NULL || jumlah == NULL || !validCount(*jumlah, MAX_KERETA)) {
        printf("Data kereta tidak valid.\n");
        return;
    }
    if (*jumlah >= MAX_KERETA) {
        printf("Data kereta sudah penuh!\n");
        return;
    }
    if (!readInt("Masukkan ID Kereta             : ", &idBaru) || idBaru <= 0) {
        printf("ID kereta harus berupa bilangan positif.\n");
        return;
    }
    if (cariKereta(k, *jumlah, idBaru) != -1) {
        printf("ID Kereta %d sudah terdaftar!\n", idBaru);
        return;
    }
    baru.idKereta = idBaru;
    if (readText("Masukkan Nama Kereta            : ", baru.namaKereta, sizeof(baru.namaKereta)) != 1 ||
        readText("Masukkan Tujuan                 : ", baru.tujuan, sizeof(baru.tujuan)) != 1) {
        printf("Input jadwal kereta dibatalkan.\n");
        return;
    }
    do {
        if (readText("Masukkan Jam Keberangkatan (HH:MM): ",
                     baru.jamKeberangkatan, sizeof(baru.jamKeberangkatan)) != 1) {
            printf("Input jadwal kereta dibatalkan.\n");
            return;
        }
        if (!validTime(baru.jamKeberangkatan)) {
            printf("Waktu harus berformat HH:MM dengan jam 00-23 dan menit 00-59.\n");
        }
    } while (!validTime(baru.jamKeberangkatan));
    do {
        if (!readMoney("Masukkan Harga Tiket            : ", &baru.hargaTiket)) {
            printf("Input jadwal kereta dibatalkan.\n");
            return;
        }
        if (!validMoney(baru.hargaTiket)) {
            printf("Harga tiket harus antara 0 dan 1000000000.\n");
        }
    } while (!validMoney(baru.hargaTiket));
    if (!readInt("Masukkan Kapasitas              : ", &baru.kapasitas) ||
        baru.kapasitas <= 0) {
        printf("Kapasitas harus berupa bilangan positif.\n");
        return;
    }
    k[*jumlah] = baru;
    (*jumlah)++;
    printf("Jadwal kereta berhasil ditambahkan!\n");
}

// Menampilkan seluruh jadwal kereta
void tampilkanKereta(JadwalKereta k[], int jumlah) {
    if (k == NULL || !validCount(jumlah, MAX_KERETA)) {
        printf("Data kereta tidak valid.\n");
        return;
    }
    if (jumlah == 0) {
        printf("Data kereta masih kosong.\n");
        return;
    }
    printf("\n=== DATA JADWAL KERETA ===\n");
    for (int i = 0; i < jumlah; i++) {
        printf("%d. ID: %d | Kereta: %s | Tujuan: %s | Berangkat: %s | Harga: Rp%.2f | Kapasitas: %d\n",
               i + 1, k[i].idKereta, k[i].namaKereta, k[i].tujuan,
               k[i].jamKeberangkatan, k[i].hargaTiket, k[i].kapasitas);
    }
}

// Mencari kereta berdasarkan ID (mengembalikan index, atau -1 jika tidak ketemu)
int cariKereta(JadwalKereta k[], int jumlah, int idKereta) {
    if (k == NULL || !validCount(jumlah, MAX_KERETA) || idKereta <= 0) {
        return -1;
    }
    for (int i = 0; i < jumlah; i++) {
        if (k[i].idKereta == idKereta) return i;
    }
    return -1;
}

// Mengubah informasi kereta
void ubahKereta(JadwalKereta k[], int jumlah, int idKereta) {
    JadwalKereta baru;
    if (k == NULL || !validCount(jumlah, MAX_KERETA) || idKereta <= 0) {
        printf("Data kereta tidak valid.\n");
        return;
    }
    int idx = cariKereta(k, jumlah, idKereta);
    if (idx == -1) {
        printf("Kereta dengan ID %d tidak ditemukan.\n", idKereta);
        return;
    }
    baru = k[idx];
    if (readText("Masukkan Nama Kereta Baru       : ", baru.namaKereta, sizeof(baru.namaKereta)) != 1 ||
        readText("Masukkan Tujuan Baru            : ", baru.tujuan, sizeof(baru.tujuan)) != 1) {
        printf("Perubahan jadwal dibatalkan.\n");
        return;
    }
    do {
        if (readText("Masukkan Jam Keberangkatan Baru (HH:MM): ",
                     baru.jamKeberangkatan, sizeof(baru.jamKeberangkatan)) != 1) {
            printf("Perubahan jadwal dibatalkan.\n");
            return;
        }
        if (!validTime(baru.jamKeberangkatan)) {
            printf("Waktu harus berformat HH:MM dengan jam 00-23 dan menit 00-59.\n");
        }
    } while (!validTime(baru.jamKeberangkatan));
    do {
        if (!readMoney("Masukkan Harga Tiket Baru       : ", &baru.hargaTiket)) {
            printf("Perubahan jadwal dibatalkan.\n");
            return;
        }
        if (!validMoney(baru.hargaTiket)) {
            printf("Harga tiket harus antara 0 dan 1000000000.\n");
        }
    } while (!validMoney(baru.hargaTiket));
    if (!readInt("Masukkan Kapasitas Baru         : ", &baru.kapasitas) ||
        baru.kapasitas <= 0) {
        printf("Kapasitas harus berupa bilangan positif.\n");
        return;
    }
    k[idx] = baru;
    printf("Data kereta berhasil diubah!\n");
}

// Menghapus data kereta
void hapusKereta(JadwalKereta k[], int *jumlah, int idKereta) {
    if (k == NULL || jumlah == NULL || !validCount(*jumlah, MAX_KERETA) ||
        idKereta <= 0) {
        printf("Data kereta tidak valid.\n");
        return;
    }
    int idx = cariKereta(k, *jumlah, idKereta);
    if (idx == -1) {
        printf("Kereta dengan ID %d tidak ditemukan.\n", idKereta);
        return;
    }
    for (int i = idx; i < *jumlah - 1; i++) k[i] = k[i + 1];
    (*jumlah)--;
    printf("Kereta dengan ID %d berhasil dihapus!\n", idKereta);
}

// Menyimpan jadwal kereta ke file
void simpanKereta(JadwalKereta k[], int jumlah) {
    if ((k == NULL && jumlah != 0) || !validCount(jumlah, MAX_KERETA)) {
        printf("Data kereta tidak valid dan tidak dapat disimpan.\n");
        return;
    }
    FILE *file = fopen("kereta.txt", "w");
    if (file == NULL) {
        printf("Gagal membuka file untuk menyimpan jadwal kereta.\n");
        return;
    }
    for (int i = 0; i < jumlah; i++) {
        fprintf(file, "%d|%s|%s|%s|%.2f|%d\n", k[i].idKereta,
                k[i].namaKereta, k[i].tujuan, k[i].jamKeberangkatan,
                k[i].hargaTiket, k[i].kapasitas);
    }
    fclose(file);
    printf("Jadwal kereta berhasil disimpan ke kereta.txt.\n");
}

// Membaca jadwal kereta dari file
void bacaKereta(JadwalKereta k[], int *jumlah) {
    if (k == NULL || jumlah == NULL) {
        printf("Data kereta tidak valid.\n");
        return;
    }
    FILE *file = fopen("kereta.txt", "r");
    if (file == NULL) {
        *jumlah = 0;
        return;
    }
    *jumlah = 0;
    while (*jumlah < MAX_KERETA) {
        JadwalKereta baru;
        if (fscanf(file, "%d|%49[^|]|%49[^|]|%19[^|]|%f|%d\n",
                   &baru.idKereta, baru.namaKereta, baru.tujuan,
                   baru.jamKeberangkatan, &baru.hargaTiket,
                   &baru.kapasitas) != 6) {
            break;
        }
        if (validTrain(&baru) && cariKereta(k, *jumlah, baru.idKereta) == -1) {
            k[*jumlah] = baru;
            (*jumlah)++;
        } else {
            printf("Data jadwal kereta pada file tidak valid; baris dilewati.\n");
        }
    }
    fclose(file);
}


 
