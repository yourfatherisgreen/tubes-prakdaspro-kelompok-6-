#include <stdio.h>
#include <stdlib.h>
#include "kereta.h"
int validCount(int jumlah, int batas) {
    return jumlah >= 0 && jumlah <= batas;
}

int maxIntValue(void) {
    return 2147483647;
}

int readLine(const char *prompt, char *buffer, int size) {
    int i;
    int ch;

    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        return 0;
    }

    for (i = 0; i < size && buffer[i] != '\0'; i++) {
        if (buffer[i] == '\n') {
            buffer[i] = '\0';
            return 1;
        }
    }

    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
    if (!feof(stdin)) {
        printf("Input terlalu panjang.\n");
        return -1;
    }
    return 1;
}

int readText(const char *prompt, char *buffer, int size) {
    do {
        int i;
        int valid = 0;

        if (readLine(prompt, buffer, size) <= 0) {
            return 0;
        }

        for (i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] != ' ' && buffer[i] != '\t') {
                valid = 1;
            }
            if (buffer[i] == '|') {
                valid = 0;
                break;
            }
        }

        if (valid) {
            return 1;
        }

        if (valid == 0) {
            printf("Input tidak boleh kosong atau mengandung '|'.\n");
        }
    } while (1);
}

int readInt(const char *prompt, int *value) {
    char buffer[64];
    char *akhir;
    long hasil;
    int ch;

    while (1) {
        printf("%s", prompt);
        if (scanf("%63s", buffer) != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Input harus berupa bilangan bulat positif.\n");
            continue;
        }

        while ((ch = getchar()) != '\n' && ch != EOF);

        hasil = strtol(buffer, &akhir, 10);
        if (*akhir == '\0' && hasil > 0 && hasil <= 2147483647L) {
            *value = (int)hasil;
            return 1;
        }
        printf("Input harus berupa bilangan bulat positif.\n");
    }
}

int readMoney(const char *prompt, float *value) {
    char buffer[64];
    char *akhir;
    float hasil;
    int ch;

    while (1) {
        printf("%s", prompt);
        if (scanf("%63s", buffer) != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Input harus berupa angka antara 0 dan 1000000000.\n");
            continue;
        }

        while ((ch = getchar()) != '\n' && ch != EOF);

        hasil = strtof(buffer, &akhir);
        if (*akhir == '\0' && hasil >= 0.0f &&
            hasil <= 1000000000.0f && hasil == hasil) {
            *value = hasil;
            return 1;
        }
        printf("Input harus berupa angka antara 0 dan 1000000000.\n");
    }
}

int validTime(const char *time) {
    int jam;
    int menit;

    if (time == NULL || time[2] != ':' || time[5] != '\0') {
        return 0;
    }
    if (time[0] < '0' || time[0] > '9' ||
        time[1] < '0' || time[1] > '9' ||
        time[3] < '0' || time[3] > '5' ||
        time[4] < '0' || time[4] > '9') {
        return 0;
    }

    jam = (time[0] - '0') * 10 + (time[1] - '0');
    menit = (time[3] - '0') * 10 + (time[4] - '0');
    return jam <= 23 && menit <= 59;
}

int validDate(const char *date) {
    int day;
    int month;
    int year;
    int daysInMonth;

    if (date == NULL || date[10] != '\0') {
        return 0;
    }
    if (date[2] != '-' || date[5] != '-') {
        return 0;
    }
    if (date[0] < '0' || date[0] > '9' || date[1] < '0' || date[1] > '9' ||
        date[3] < '0' || date[3] > '9' || date[4] < '0' || date[4] > '9' ||
        date[6] < '0' || date[6] > '9' || date[7] < '0' || date[7] > '9' ||
        date[8] < '0' || date[8] > '9' || date[9] < '0' || date[9] > '9') {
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

int validStatus(int status) {
    return status >= belumDibayar && status <= dibatalkan;
}

int validMoney(float value) {
    return value == value && value >= 0.0f && value <= 1000000000.0f;
}

int validPassenger(const Penumpang *p) {
    return p != NULL && p->idPenumpang > 0 &&
           p->nama[0] != '\0' && p->noIdentitas[0] != '\0' &&
           p->noHP[0] != '\0';
}

int validTrain(const JadwalKereta *k) {
    return k != NULL && k->idKereta > 0 &&
           k->namaKereta[0] != '\0' && k->tujuan[0] != '\0' &&
           validTime(k->jamKeberangkatan) && validMoney(k->hargaTiket) &&
           k->kapasitas > 0;
}

int validTransaction(const Transaksi *t) {
    return t != NULL && t->idTransaksi > 0 &&
           t->idPenumpang > 0 && t->idKereta > 0 &&
           t->jumlahTiket > 0 && t->nomorKursi[0] != '\0' &&
           validMoney(t->totalHarga) && validMoney(t->jumlahBayar) &&
           validMoney(t->kembalian) && validDate(t->tanggal) &&
           validStatus(t->status);
}