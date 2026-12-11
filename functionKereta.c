#include <stdio.h>
#include "kereta.h"

static int validCount(int jumlah, int batas) {
    return jumlah >= 0 && jumlah <= batas;
}

static int maxIntValue(void) {
    return (int)(((unsigned int)-1) >> 1);
}

static int readLine(const char *prompt, char *buffer, int size) {
    int c;
    size_t length;

    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        return 0;
    }

    length = 0;
    while (buffer[length] != '\0' && buffer[length] != '\n') {
        length++;
    }
    if (buffer[length] == '\n') {
        buffer[length] = '\0';
    } else if (!feof(stdin)) {
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        printf("Input terlalu panjang.\n");
        return -1;
    }

    return 1;
}

static int readText(const char *prompt, char *buffer, int size) {
    int result;
    int i;
    int hasNonSpace;

    do {
        result = readLine(prompt, buffer, size);
        if (result <= 0) {
            return result;
        }

        hasNonSpace = 0;
        for (i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] != ' ' && buffer[i] != '\t') {
                hasNonSpace = 1;
            }
            if (buffer[i] == '|') {
                hasNonSpace = 0;
                break;
            }
        }
        if (!hasNonSpace) {
            printf("Input tidak boleh kosong atau mengandung '|'.\n");
        }
    } while (!hasNonSpace);

    return 1;
}

static int readInt(const char *prompt, int *value) {
    char buffer[64];
    int result;
    int i = 0;
    int negative = 0;
    int hasDigit = 0;
    unsigned int parsed = 0;
    unsigned int limit;
    unsigned int maxValue = (unsigned int)maxIntValue();

    do {
        result = readLine(prompt, buffer, sizeof(buffer));
        if (result == 0) {
            return 0;
        }
        if (result < 0) {
            continue;
        }

        while (buffer[i] == ' ' || buffer[i] == '\t') {
            i++;
        }
        if (buffer[i] == '+' || buffer[i] == '-') {
            negative = buffer[i] == '-';
            i++;
        }
        limit = negative ? maxValue + 1U : maxValue;

        for (; buffer[i] != '\0' && buffer[i] != ' ' && buffer[i] != '\t'; i++) {
            unsigned int digit;
            if (buffer[i] < '0' || buffer[i] > '9') {
                break;
            }
            digit = (unsigned int)(buffer[i] - '0');
            if (parsed > (limit - digit) / 10U) {
                break;
            }
            parsed = parsed * 10U + digit;
            hasDigit = 1;
        }
        while (buffer[i] == ' ' || buffer[i] == '\t') {
            i++;
        }

        if (hasDigit && buffer[i] == '\0') {
            if (negative) {
                *value = parsed == maxValue + 1U
                    ? -maxIntValue() - 1
                    : -(int)parsed;
            } else {
                *value = (int)parsed;
            }
            return 1;
        }

        printf("Input harus berupa bilangan bulat yang valid.\n");
        i = 0;
        negative = 0;
        hasDigit = 0;
        parsed = 0;
    } while (1);
}

static int readMoney(const char *prompt, float *value) {
    char buffer[64];
    int result;
    int i;
    int negative;
    int hasDigit;
    int decimalPoint;
    double parsed;
    double fractionScale;

    do {
        result = readLine(prompt, buffer, sizeof(buffer));
        if (result == 0) {
            return 0;
        }
        if (result < 0) {
            continue;
        }

        i = 0;
        negative = 0;
        hasDigit = 0;
        decimalPoint = 0;
        parsed = 0.0;
        fractionScale = 0.1;

        while (buffer[i] == ' ' || buffer[i] == '\t') {
            i++;
        }
        if (buffer[i] == '+' || buffer[i] == '-') {
            negative = buffer[i] == '-';
            i++;
        }
        for (; buffer[i] != '\0' && buffer[i] != ' ' && buffer[i] != '\t'; i++) {
            if (buffer[i] == '.' && !decimalPoint) {
                decimalPoint = 1;
            } else if (buffer[i] >= '0' && buffer[i] <= '9') {
                int digit = buffer[i] - '0';
                hasDigit = 1;
                if (decimalPoint) {
                    parsed += digit * fractionScale;
                    fractionScale *= 0.1;
                } else {
                    parsed = parsed * 10.0 + digit;
                }
                if (parsed > 1000000000.0) {
                    break;
                }
            } else {
                break;
            }
        }
        while (buffer[i] == ' ' || buffer[i] == '\t') {
            i++;
        }

        if (hasDigit && buffer[i] == '\0' && parsed <= 1000000000.0) {
            *value = (float)(negative ? -parsed : parsed);
            return 1;
        }
        printf("Input harus berupa angka antara -1000000000 dan 1000000000.\n");
    } while (1);
}

static int validTime(const char *time) {
    return time != NULL &&
           time[0] >= '0' && time[0] <= '2' &&
           time[1] >= '0' && time[1] <= '9' &&
           time[2] == ':' &&
           time[3] >= '0' && time[3] <= '5' &&
           time[4] >= '0' && time[4] <= '9' &&
           time[5] == '\0' &&
           ((time[0] - '0') * 10 + time[1] - '0') <= 23;
}

static int validDate(const char *date) {
    int day;
    int month;
    int year;
    int daysInMonth;

    if (date == NULL || date[0] < '0' || date[0] > '9' ||
        date[1] < '0' || date[1] > '9' || date[2] != '-' ||
        date[3] < '0' || date[3] > '9' || date[4] < '0' ||
        date[4] > '9' || date[5] != '-' ||
        date[6] < '0' || date[6] > '9' || date[7] < '0' ||
        date[7] > '9' || date[8] < '0' || date[8] > '9' ||
        date[9] < '0' || date[9] > '9' || date[10] != '\0') {
        return 0;
    }

    day = (date[0] - '0') * 10 + date[1] - '0';
    month = (date[3] - '0') * 10 + date[4] - '0';
    year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 +
           (date[8] - '0') * 10 + date[9] - '0';
    if (year == 0 || month < 1 || month > 12) {
        return 0;
    }

    daysInMonth = 31;
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        daysInMonth = 30;
    } else if (month == 2) {
        daysInMonth = 28;
        if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0)) {
            daysInMonth = 29;
        }
    }
    if (day < 1 || day > daysInMonth) {
        return 0;
    }
    return 1;
}

static int validStatus(int status) {
    return status >= belumDibayar && status <= dibatalkan;
}

static int validMoney(float value) {
    return value == value && value >= 0.0f && value <= 1000000000.0f;
}

static int validPassenger(const Penumpang *p) {
    return p != NULL && p->idPenumpang > 0 &&
           p->nama[0] != '\0' && p->noIdentitas[0] != '\0' &&
           p->noHP[0] != '\0';
}

static int validTrain(const JadwalKereta *k) {
    return k != NULL && k->idKereta > 0 &&
           k->namaKereta[0] != '\0' && k->tujuan[0] != '\0' &&
           validTime(k->jamKeberangkatan) && validMoney(k->hargaTiket) &&
           k->kapasitas > 0;
}

static int validTransaction(const Transaksi *t) {
    return t != NULL && t->idTransaksi > 0 &&
           t->idPenumpang > 0 && t->idKereta > 0 &&
           t->jumlahTiket > 0 && t->nomorKursi[0] != '\0' &&
           validMoney(t->totalHarga) && validMoney(t->jumlahBayar) &&
           validMoney(t->kembalian) && validDate(t->tanggal) &&
           validStatus(t->status);
}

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
