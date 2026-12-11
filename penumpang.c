#include <stdio.h>
#include "kereta.h"
// Menambahkan penumpang baru
void tambahPenumpang(Penumpang *p, int *jumlah) {
    Penumpang baru;
    if (p == NULL || jumlah == NULL || !validCount(*jumlah, MAX_PENUMPANG)) {
        printf("Data penumpang tidak valid.\n");
        return;
    }
    if (*jumlah >= MAX_PENUMPANG) {
        printf("Data penumpang sudah penuh!\n");
        return;
    }

    int idBaru;
    if (!readInt("Masukkan ID Penumpang : ", &idBaru) || idBaru <= 0) {
        printf("ID penumpang harus berupa bilangan positif.\n");
        return;
    }

    // Cek agar ID tidak duplikat
    if (cariPenumpang(p, *jumlah, idBaru) != -1) {
        printf("ID Penumpang %d sudah terdaftar!\n", idBaru);
        return;
    }

    baru.idPenumpang = idBaru;
    if (readText("Masukkan Nama         : ", baru.nama, sizeof(baru.nama)) != 1 ||
        readText("Masukkan No Identitas : ", baru.noIdentitas, sizeof(baru.noIdentitas)) != 1 ||
        readText("Masukkan No HP        : ", baru.noHP, sizeof(baru.noHP)) != 1) {
        printf("Input penumpang dibatalkan.\n");
        return;
    }

    p[*jumlah] = baru;
    (*jumlah)++;
    printf("Penumpang berhasil ditambahkan!\n");
}

// Menampilkan seluruh data penumpang
void tampilkanPenumpang(Penumpang p[], int jumlah) {
    if (p == NULL || !validCount(jumlah, MAX_PENUMPANG)) {
        printf("Data penumpang tidak valid.\n");
        return;
    }
    if (jumlah == 0) {
        printf("Data penumpang masih kosong.\n");
        return;
    }

    printf("\n=== DATA PENUMPANG ===\n");
    for (int i = 0; i < jumlah; i++) {
        printf("%d. ID: %d | Nama: %s | No. Identitas: %s | No. HP: %s\n",
               i + 1,
               p[i].idPenumpang,
               p[i].nama,
               p[i].noIdentitas,
               p[i].noHP);
    }
}

// Mencari penumpang berdasarkan ID (mengembalikan index, atau -1 jika tidak ketemu)
int cariPenumpang(Penumpang p[], int jumlah, int idPenumpang) {
    if (p == NULL || !validCount(jumlah, MAX_PENUMPANG) || idPenumpang <= 0) {
        return -1;
    }
    for (int i = 0; i < jumlah; i++) {
        if (p[i].idPenumpang == idPenumpang) {
            return i;
        }
    }
    return -1;
}

// Mengubah data penumpang
void ubahPenumpang(Penumpang p[], int jumlah, int idPenumpang) {
    Penumpang baru;
    if (p == NULL || !validCount(jumlah, MAX_PENUMPANG) || idPenumpang <= 0) {
        printf("Data penumpang tidak valid.\n");
        return;
    }
    int idx = cariPenumpang(p, jumlah, idPenumpang);
    if (idx == -1) {
        printf("Penumpang dengan ID %d tidak ditemukan.\n", idPenumpang);
        return;
    }

    printf("Data ditemukan: %s\n", p[idx].nama);
    baru = p[idx];
    if (readText("Masukkan Nama Baru         : ", baru.nama, sizeof(baru.nama)) != 1 ||
        readText("Masukkan No Identitas Baru : ", baru.noIdentitas, sizeof(baru.noIdentitas)) != 1 ||
        readText("Masukkan No HP Baru        : ", baru.noHP, sizeof(baru.noHP)) != 1) {
        printf("Perubahan data penumpang dibatalkan.\n");
        return;
    }

    p[idx] = baru;
    printf("Data penumpang berhasil diubah!\n");
}

// Menghapus data penumpang
void hapusPenumpang(Penumpang p[], int *jumlah, int idPenumpang) {
    if (p == NULL || jumlah == NULL || !validCount(*jumlah, MAX_PENUMPANG) ||
        idPenumpang <= 0) {
        printf("Data penumpang tidak valid.\n");
        return;
    }
    int idx = cariPenumpang(p, *jumlah, idPenumpang);
    if (idx == -1) {
        printf("Penumpang dengan ID %d tidak ditemukan.\n", idPenumpang);
        return;
    }

    // Geser elemen setelah idx ke kiri
    for (int i = idx; i < *jumlah - 1; i++) {
        p[i] = p[i + 1];
    }

    (*jumlah)--;
    printf("Penumpang dengan ID %d berhasil dihapus!\n", idPenumpang);
}

// Menyimpan data penumpang ke file
void simpanPenumpang(Penumpang p[], int jumlah) {
    if ((p == NULL && jumlah != 0) || !validCount(jumlah, MAX_PENUMPANG)) {
        printf("Data penumpang tidak valid dan tidak dapat disimpan.\n");
        return;
    }
    FILE *file = fopen("penumpang.txt", "w");
    if (file == NULL) {
        printf("Gagal membuka file untuk menyimpan data.\n");
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        fprintf(file, "%d|%s|%s|%s\n",
                p[i].idPenumpang,
                p[i].nama,
                p[i].noIdentitas,
                p[i].noHP);
    }

    fclose(file);
    printf("Data penumpang berhasil disimpan ke penumpang.txt.\n");
}

// Membaca data penumpang dari file
void bacaPenumpang(Penumpang p[], int *jumlah) {
    if (p == NULL || jumlah == NULL) {
        printf("Data penumpang tidak valid.\n");
        return;
    }
    FILE *file = fopen("penumpang.txt", "r");
    if (file == NULL) {
        *jumlah = 0;
        return;
    }

    *jumlah = 0;
    while (*jumlah < MAX_PENUMPANG) {
        Penumpang baru;
        if (fscanf(file, "%d|%49[^|]|%29[^|]|%19[^\n]\n",
                   &baru.idPenumpang, baru.nama, baru.noIdentitas,
                   baru.noHP) != 4) {
            break;
        }
        if (validPassenger(&baru) && cariPenumpang(p, *jumlah, baru.idPenumpang) == -1) {
            p[*jumlah] = baru;
            (*jumlah)++;
        } else {
            printf("Data penumpang pada file tidak valid; baris dilewati.\n");
        }
    }

    fclose(file);
}