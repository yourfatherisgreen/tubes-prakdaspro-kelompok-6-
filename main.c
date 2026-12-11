#include <stdio.h>
#include "kereta.h"

int main() {
    Penumpang p[MAX_PENUMPANG];
    JadwalKereta k[MAX_KERETA];
    Transaksi t[MAX_TRANSAKSI];
    int jumlahPenumpang = 0;
    int jumlahKereta = 0;
    int jumlahTransaksi = 0;
    int menuUtama, menu, id, idx, idPenumpang, idKereta, jumlahTiket;
    int status;
    float jumlahBayar;

    bacaPenumpang(p, &jumlahPenumpang);
    bacaKereta(k, &jumlahKereta);
    bacaTransaksi(t, &jumlahTransaksi);

    do {
        printf("\n=== SISTEM PEMESANAN TIKET KERETA ===\n");
        printf("1. Kelola penumpang\n");
        printf("2. Kelola jadwal kereta\n");
        printf("3. Kelola transaksi dan pembayaran\n");
        printf("4. Simpan semua data\n");
        printf("0. Keluar\n");
        printf("Pilih menu: ");
        if (scanf("%d", &menuUtama) != 1) {
            if (feof(stdin)) break;
            printf("Input harus berupa angka.\n");
            while (getchar() != '\n');
            continue;
        }
        getchar();

        switch (menuUtama) {
            case 1:
                do {
                    printf("\n=== MENU PENUMPANG ===\n");
                    printf("1. Tambah penumpang\n");
                    printf("2. Tampilkan penumpang\n");
                    printf("3. Cari penumpang\n");
                    printf("4. Ubah penumpang\n");
                    printf("5. Hapus penumpang\n");
                    printf("0. Kembali\n");
                    printf("Pilih menu: ");
                    fflush(stdout);
                    scanf("%d", &menu);
                    if (feof(stdin)) { menuUtama = 0; menu = 0; break; }
                    getchar();
                    switch (menu) {
                        case 1:
                            tambahPenumpang(p, &jumlahPenumpang);
                            break;
                        case 2:
                            tampilkanPenumpang(p, jumlahPenumpang);
                            break;
                        case 3:
                            printf("\nMasukkan ID penumpang: ");
                            if (scanf("%d", &id) != 1) { while (getchar() != '\n'); printf("ID harus berupa angka.\n"); break; }
                            getchar();
                            idx = cariPenumpang(p, jumlahPenumpang, id);
                            if (idx == -1) printf("Penumpang tidak ditemukan.\n");
                            else printf("ID: %d | Nama: %s | Identitas: %s | HP: %s\n", p[idx].idPenumpang, p[idx].nama, p[idx].noIdentitas, p[idx].noHP);
                            break;
                        case 4:
                            printf("\nMasukkan ID penumpang: ");
                            if (scanf("%d", &id) != 1) { while (getchar() != '\n'); printf("ID harus berupa angka.\n"); break; }
                            getchar();
                            ubahPenumpang(p, jumlahPenumpang, id);
                            break;
                        case 5:
                            printf("\nMasukkan ID penumpang: ");
                            if (scanf("%d", &id) != 1) { while (getchar() != '\n'); printf("ID harus berupa angka.\n"); break; }
                            getchar();
                            hapusPenumpang(p, &jumlahPenumpang, id);
                            break;
                        case 0:
                            break;
                        default:
                            printf("Pilihan tidak tersedia.\n");
                    }
                } while (menu != 0);
                break;

            case 2:
                do {
                    printf("\n=== MENU KERETA ===\n");
                    printf("1. Tambah jadwal kereta\n");
                    printf("2. Tampilkan jadwal kereta\n");
                    printf("3. Cari kereta\n");
                    printf("4. Ubah jadwal kereta\n");
                    printf("5. Hapus jadwal kereta\n");
                    printf("0. Kembali\n");
                    printf("Pilih menu: ");
                    fflush(stdout);
                    scanf("%d", &menu);
                    if (feof(stdin)) { menuUtama = 0; menu = 0; break; }
                    getchar();
                    switch (menu) {
                        case 1:
                            tambahKereta(k, &jumlahKereta);
                            break;
                        case 2:
                            tampilkanKereta(k, jumlahKereta);
                            break;
                        case 3:
                            printf("Masukkan ID kereta: ");
                            scanf("%d", &id);
                            idx = cariKereta(k, jumlahKereta, id);
                            if (idx == -1) printf("Kereta tidak ditemukan.\n");
                            else printf("ID: %d | Kereta: %s | Tujuan: %s | Berangkat: %s | Harga: Rp%.2f | Kapasitas: %d\n", k[idx].idKereta, k[idx].namaKereta, k[idx].tujuan, k[idx].jamKeberangkatan, k[idx].hargaTiket, k[idx].kapasitas);
                            break;
                        case 4:
                            printf("Masukkan ID kereta: ");
                            scanf("%d", &id);
                            ubahKereta(k, jumlahKereta, id);
                            break;
                        case 5:
                            printf("Masukkan ID kereta: ");
                            scanf("%d", &id);
                            hapusKereta(k, &jumlahKereta, id);
                            break;
                        case 0:
                            break;
                        default:
                            printf("Pilihan tidak tersedia.\n");
                    }
                } while (menu != 0);
                break;

            case 3:
                do {
                    printf("\n=== MENU TRANSAKSI ===\n");
                    printf("1. Buat pemesanan\n");
                    printf("2. Tampilkan transaksi\n");
                    printf("3. Detail transaksi\n");
                    printf("4. Proses pembayaran dan cetak struk\n");
                    printf("5. Ubah status transaksi\n");
                    printf("6. Tampilkan transaksi berdasarkan status\n");
                    printf("7. Tampilkan tiket belum dibayar\n");
                    printf("8. Urutkan transaksi berdasarkan ID\n");
                    printf("0. Kembali\n");
                    printf("Pilih menu: ");
                    fflush(stdout);
                    scanf("%d", &menu);
                    if (feof(stdin)) { menuUtama = 0; menu = 0; break; }
                    getchar();
                    switch (menu) {
                        case 1:
                            if (jumlahKereta == 0) {
                                printf("Jadwal kereta belum tersedia. Tambahkan data kereta pada modul kereta terlebih dahulu.\n");
                                break;
                            }
                            tampilkanPenumpang(p, jumlahPenumpang);
                            tampilkanKereta(k, jumlahKereta);
                            printf("Masukkan ID penumpang: ");
                            scanf("%d", &idPenumpang);
                            if (cariPenumpang(p, jumlahPenumpang, idPenumpang) == -1) {
                                printf("Penumpang tidak ditemukan.\n");
                                break;
                            }
                            printf("Masukkan ID kereta: ");
                            scanf("%d", &idKereta);
                            if (cariKereta(k, jumlahKereta, idKereta) == -1) {
                                printf("Kereta tidak ditemukan.\n");
                                break;
                            }
                            printf("Jumlah tiket: ");
                            scanf("%d", &jumlahTiket);
                            tambahTransaksi(t, &jumlahTransaksi, idPenumpang, idKereta, jumlahTiket);
                            idx = jumlahTransaksi - 1;
                            if (jumlahTransaksi > 0 && t[idx].idPenumpang == idPenumpang && t[idx].idKereta == idKereta) {
                                t[idx].totalHarga = hitungTotal(k[cariKereta(k, jumlahKereta, idKereta)].hargaTiket, t[idx].jumlahTiket);
                            }
                            break;
                        case 2:
                            tampilkanTransaksi(t, jumlahTransaksi);
                            break;
                        case 3:
                            printf("Masukkan ID transaksi: ");
                            scanf("%d", &id);
                            detailTransaksi(t, jumlahTransaksi, id);
                            break;
                        case 4:
                            printf("Masukkan ID transaksi: ");
                            scanf("%d", &id);
                            idx = cariTransaksi(t, jumlahTransaksi, id);
                            if (idx == -1) {
                                printf("Transaksi tidak ditemukan.\n");
                                break;
                            }
                            if (t[idx].status == dibatalkan) {
                                printf("Transaksi dibatalkan dan tidak dapat dibayar.\n");
                                break;
                            }
                            if (t[idx].idKereta < 0 || cariKereta(k, jumlahKereta, t[idx].idKereta) == -1 || cariPenumpang(p, jumlahPenumpang, t[idx].idPenumpang) == -1) {
                                printf("Data penumpang atau jadwal kereta untuk transaksi tidak tersedia.\n");
                                break;
                            }
                            printf("Total pembayaran: Rp%.2f\nMasukkan jumlah bayar: Rp", t[idx].totalHarga);
                            scanf("%f", &jumlahBayar);
                            prosesPembayaran(&t[idx], jumlahBayar);
                            if (t[idx].status == sudahDibayar) {
                                tampilkanStruk(t[idx], p[cariPenumpang(p, jumlahPenumpang, t[idx].idPenumpang)], k[cariKereta(k, jumlahKereta, t[idx].idKereta)]);
                            }
                            break;
                        case 5:
                            printf("Masukkan ID transaksi: ");
                            scanf("%d", &id);
                            printf("Status (0=belum dibayar, 1=sudah dibayar, 2=dibatalkan): ");
                            scanf("%d", &status);
                            ubahStatus(t, jumlahTransaksi, id, status);
                            break;
                        case 6:
                            printf("Status (0=belum dibayar, 1=sudah dibayar, 2=dibatalkan): ");
                            scanf("%d", &status);
                            tampilkanBerdasarkanStatus(t, jumlahTransaksi, status);
                            break;
                        case 7:
                            tampilkanTiketBelumDibayar(t, jumlahTransaksi);
                            break;
                        case 8:
                            sortingTransaksi(t, jumlahTransaksi);
                            tampilkanTransaksi(t, jumlahTransaksi);
                            break;
                        case 0:
                            break;
                        default:
                            printf("Pilihan tidak tersedia.\n");
                    }
                } while (menu != 0);
                break;

            case 4:
                simpanPenumpang(p, jumlahPenumpang);
                simpanTransaksi(t, jumlahTransaksi);
                simpanKereta(k, jumlahKereta);
                break;
            case 0:
                simpanPenumpang(p, jumlahPenumpang);
                simpanTransaksi(t, jumlahTransaksi);
                simpanKereta(k, jumlahKereta);
                printf("Data tersimpan. Program selesai.\n");
                break;
            default:
                printf("Pilihan tidak tersedia.\n");
        }
    } while (menuUtama != 0);

    return 0;
}



