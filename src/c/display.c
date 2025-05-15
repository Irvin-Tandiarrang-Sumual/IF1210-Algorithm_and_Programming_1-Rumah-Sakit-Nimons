#include <stdio.h>
#include <stdlib.h>
#include "display.h"

void tampilkanPilihanSortir(){
    printf("Urutkan berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf(">>> Pilihan: ");
}
void tampilkanUrutanSortir(){
    printf("\nUrutan sort?\n");
    printf("1. ASC (A-Z)\n");
    printf("2. DESC (Z-A)\n");
    printf(">>> Pilihan: ");
}

void tampilkanUser(ListUser DataUser){
    printf("+----+-----------+-----------+------------+\n");
    printf("| ID | Nama      | Role      | Penyakit   |\n");
    printf("+----+-----------+-----------+------------+\n");
    for (int i = 0; i < DataUser.nEff; i++) { // Menampilkan kecuali manager
        if (strcmp(DataUser.buffer[i].role.data, "manager") != 0) {
            printf("| %-2d | %-9s | %-9s | %-10s |\n", DataUser.buffer[i].id, 
            DataUser.buffer[i].username.data, DataUser.buffer[i].role.data, 
            DataUser.buffer[i].riwayat_penyakit.data);
        }
    }
    printf("+----+-----------+-----------+------------+\n");
}

void tampilkanDokter(ListUser DataUser){
    printf("+----+-----------+\n");
    printf("| ID | Nama      |\n");
    printf("+----+-----------+\n");
    for (int i = 0; i < DataUser.nEff; i++) {
        if (strcmp(DataUser.buffer[i].role.data, "dokter") == 0){
            printf("| %-2d | %-9s |\n", DataUser.buffer[i].id, DataUser.buffer[i].username.data);
        }
    }
    printf("+----+-----------+\n");
}

void tampilkanPasien(ListUser DataUser){
    printf("+----+-----------+------------+\n");
    printf("| ID | Nama      | Penyakit   |\n");
    printf("+----+-----------+------------+\n");
    for (int i = 0; i < DataUser.nEff; i++) {
        if (strcmp(DataUser.buffer[i].role.data, "pasien") == 0){
            printf("| %-2d | %-9s | %-10s |\n", DataUser.buffer[i].id, 
                DataUser.buffer[i].username.data, DataUser.buffer[i].riwayat_penyakit.data);
        }
    }
    printf("+----+-----------+------------+\n");
}