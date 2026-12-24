#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

struct Barang {
    int kelompok;          /* 0=Semen, 1=Cat, 2=Keramik, 3=Sanitasi, 4=Elektronik */
    char nama[50];
    char deskripsi[100];
    int harga;
};

struct Barang data[200];
int jumlah = 0;
char namaKelompok[5][20] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};

int bacaAngka() {
    char temp[20];
    scanf(" %19[^\n]", temp);
    return atoi(temp);
}

/* format file: kelompok, nama, deskripsi, harga */
void muatData() {
    FILE *f = fopen("data.txt", "r");
    if (f == NULL) {
        return;
    }
    while (jumlah < 200 && fscanf(f, "%d", &data[jumlah].kelompok) == 1) {
        fscanf(f, " %49[^\n]", data[jumlah].nama);
        fscanf(f, " %99[^\n]", data[jumlah].deskripsi);
        fscanf(f, "%d", &data[jumlah].harga);
        jumlah++;
    }
    fclose(f);
}

void simpanData() {
    FILE *f = fopen("data.txt", "w");
    int i;
    if (f == NULL) {
        printf("Gagal menyimpan data!\n");
        return;
    }
    for (i = 0; i < jumlah; i++) {
        fprintf(f, "%d\n%s\n%s\n%d\n", data[i].kelompok, data[i].nama,
                data[i].deskripsi, data[i].harga);
    }
    fclose(f);
    printf("Data tersimpan.\n");
}

void tampilkanData() {
    int k, i, ada;
    for (k = 0; k < 5; k++) {
        printf("\n=== %s ===\n", namaKelompok[k]);
        ada = 0;
        for (i = 0; i < jumlah; i++) {
            if (data[i].kelompok == k) {
                printf("%d. %s - Rp%d\n", i + 1, data[i].nama, data[i].harga);
                printf("   %s\n", data[i].deskripsi);
                ada = 1;
            }
        }
        if (ada == 0) {
            printf("   (kosong)\n");
        }
    }
}


int pilihBarang() {
    int nomor;
    if (jumlah == 0) {
        printf("Data masih kosong.\n");
        return -1;
    }
    tampilkanData();
    do {
        printf("\nNomor barang (0 = batal): ");
        nomor = bacaAngka();
    } while (nomor < 0 || nomor > jumlah);
    return nomor - 1;
}

void tambahData() {
    int k, i;
    if (jumlah == 200) {
        printf("Data penuh.\n");
        return;
    }
    for (i = 0; i < 5; i++) {
        printf("%d. %s\n", i + 1, namaKelompok[i]);
    }
    do {
        printf("Kelompok (0 = batal): ");
        k = bacaAngka();
    } while (k < 0 || k > 5);
    if (k == 0) {
        return;
    }
    data[jumlah].kelompok = k - 1;
    printf("Nama      : ");
    scanf(" %49[^\n]", data[jumlah].nama);
    printf("Deskripsi : ");
    scanf(" %99[^\n]", data[jumlah].deskripsi);
    do {
        printf("Harga     : ");
        data[jumlah].harga = bacaAngka();
    } while (data[jumlah].harga <= 0);
    jumlah++;
    simpanData();
}

void ubahData() {
    int i, pilih;
    i = pilihBarang();
    if (i == -1) {
        return;
    }
    printf("\n1. Nama\n2. Deskripsi\n3. Harga\n");
    do {
        printf("Yang diubah (0 = batal): ");
        pilih = bacaAngka();
    } while (pilih < 0 || pilih > 3);

    if (pilih == 1) {
        printf("Nama baru      : ");
        scanf(" %49[^\n]", data[i].nama);
    } else if (pilih == 2) {
        printf("Deskripsi baru : ");
        scanf(" %99[^\n]", data[i].deskripsi);
    } else if (pilih == 3) {
        do {
            printf("Harga baru     : ");
            data[i].harga = bacaAngka();
        } while (data[i].harga <= 0);
    } else {
        return;
    }
    simpanData();
}

void hapusData() {
    int i, j;
    char jawab[10];
    i = pilihBarang();
    if (i == -1) {
        return;
    }
    printf("Hapus \"%s\"? (y/n): ", data[i].nama);
    scanf(" %9[^\n]", jawab);
    if (jawab[0] == 'y' || jawab[0] == 'Y') {
        for (j = i; j < jumlah - 1; j++) {
            data[j] = data[j + 1];       /* geser data ke kiri */
        }
        jumlah--;
        simpanData();
    }
}

/* ---------- Menu ---------- */

int menuUtama() {
    char menu[5][20] = {"(T)ambah Data", "(U)bah Data", "(H)apus Data",
                        "Tampi(l)kan Data", "(K)eluar"};
    int sorot = 0;
    int i, tombol;

    while (1) {
        system("cls");
        printf("=== INVENTORY TOKO BANGUNAN ===\n\n");
        for (i = 0; i < 5; i++) {
            if (i == sorot) {
                printf(" > %s\n", menu[i]);
            } else {
                printf("   %s\n", menu[i]);
            }
        }

        tombol = getch();
        if (tombol == 224 || tombol == 0) {        /* tombol panah */
            tombol = getch();
            if (tombol == 72 && sorot > 0) {       /* panah atas */
                sorot--;
            }
            if (tombol == 80 && sorot < 4) {       /* panah bawah */
                sorot++;
            }
        } else if (tombol == 13) {                 /* enter */
            return sorot;
        } else if (tombol == 't' || tombol == 'T') {
            return 0;
        } else if (tombol == 'u' || tombol == 'U') {
            return 1;
        } else if (tombol == 'h' || tombol == 'H') {
            return 2;
        } else if (tombol == 'l' || tombol == 'L') {
            return 3;
        } else if (tombol == 'k' || tombol == 'K') {
            return 4;
        }
    }
}

int main() {
    int pilihan;
    muatData();
    do {
        pilihan = menuUtama();
        system("cls");
        if (pilihan == 0) {
            tambahData();
        } else if (pilihan == 1) {
            ubahData();
        } else if (pilihan == 2) {
            hapusData();
        } else if (pilihan == 3) {
            tampilkanData();
        }
        if (pilihan != 4) {
            printf("\nTekan sembarang tombol...");
            getch();
        }
    } while (pilihan != 4);
    return 0;
}