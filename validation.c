#include <stdio.h>
#include "kereta.h"
int validCount(int jumlah, int batas) {
    return jumlah >= 0 && jumlah <= batas;
}

int maxIntValue(void) {
    return (int)(((unsigned int)-1) >> 1);
}

int readLine(const char *prompt, char *buffer, int size) {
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

int readText(const char *prompt, char *buffer, int size) {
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

int readInt(const char *prompt, int *value) {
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

int readMoney(const char *prompt, float *value) {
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

int validTime(const char *time) {
    return time != NULL &&
           time[0] >= '0' && time[0] <= '2' &&
           time[1] >= '0' && time[1] <= '9' &&
           time[2] == ':' &&
           time[3] >= '0' && time[3] <= '5' &&
           time[4] >= '0' && time[4] <= '9' &&
           time[5] == '\0' &&
           ((time[0] - '0') * 10 + time[1] - '0') <= 23;
}

int validDate(const char *date) {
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