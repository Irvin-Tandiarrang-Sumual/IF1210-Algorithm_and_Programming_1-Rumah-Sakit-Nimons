#include <stdlib.h>
#include <stdio.h>
#include "MAIN_user.h"

void lihat_user_berdasarkan_role(ListUser DataUser, char* role){
    // Minta kriteria menampilankanya
    // role : dokter, pasien, user (general)
    int choice, order;
    tampilkanPilihanSortir();
    scanf("%i", &choice);
    printf("\033[0m");
    tampilkanUrutanSortir();
    scanf("%i", &order);
    printf("\033[0m");

    sortBasedOn(&DataUser, choice, order, role);

    // Cek mo nampilin yg mana
    if (strcmp(role, "pasien") == 0){
        tampilkanPasien(DataUser, "lihat", UNEXISTS, NULL);
    } else if (strcmp(role, "dokter") == 0){
        tampilkanDokter(DataUser, "lihat", UNEXISTS);
    } else { // dah pasti general
        tampilkanUser(DataUser, "lihat", UNEXISTS); // Anggap aja indeksnya sembarang
    }

    mergeSortID(&DataUser, 0, DataUser.nEff - 1, TRUE);
}

void cari_user(ListUser DataUser, char* role){
    // Tentukan based on apa dulu
    tampilkanPilihanCariUser(role);
    int choice;
    scanf("%i", &choice);

    if (choice == 1){ // Berdasarkan ID
        int id;
        printf("\n>>> Masukkan nomor ID %s: \033[5;33m", role);
        scanf("%i", &id);
        printf("\033[5;33m");
        // Bisa langsung binarysearch karena DataUser input sudah terurut based on ID secara menaik
        int idx = binarySearchID(DataUser.buffer, 0, DataUser.nEff - 1, id); 
        if (idx != UNEXISTS && strcmp(DataUser.buffer[idx].role.data, "manager") != 0){ // Selain manager
            printf("\nMenampilkan %s dengan nomor ID %d...\n",role, id);
            if (strcmp(role, "user") == 0){
                tampilkanUser(DataUser, "cari", idx);
            } else if (strcmp(role, "dokter") == 0) {
                tampilkanDokter(DataUser, "cari", idx);
            } else { // pasien
                tampilkanPasien(DataUser, "cari", idx, NULL);
            }
            return;
        } else {
            printf("\nTidak ditemukan %s dengan nomor ID %d!\n",role, id);
            return;
        }
    } else if (choice == 2) { // Berdasarkan username
        String nama;
        printf("\n>>> Masukkan nama %s: \033[5;33m", role);
        getString(&nama);
        printf("\033[0m");
        int idx = userExists(&DataUser, nama);
        if (idx != UNEXISTS && strcmp(DataUser.buffer[idx].role.data, "manager") != 0) { // Selain manager
            printf("\nMenampilkan %s dengan nama %s...\n", role, nama.data);
            if (strcmp(role, "user") == 0){
                tampilkanUser(DataUser, "cari", idx);
            } else if (strcmp(role, "dokter") == 0) {
                tampilkanDokter(DataUser, "cari", idx);
            } else { // pasien
                tampilkanPasien(DataUser, "cari", idx,NULL);
            }
            freeString(&nama);
            return;
        } else {
            printf("\nTidak ditemukan %s dengan nama %s!\n", role, nama.data);
            freeString(&nama);
            return;
        }
    } else { // choice == 3 (khusus untuk pasien)
        // Minta input
        String penyakit;
        printf("\n>>> Masukkan nama penyakit: \033[5;33m");
        getString(&penyakit);
        printf("\033[0m");
        tampilkanPilihanSortir();
        int sortChoice;
        scanf("%i", &sortChoice);
        printf("\033[0m");
        tampilkanUrutanSortir();
        int order;
        scanf("%i", &order);
        printf("\033[0m");

        // Cek dulu ada atau engga
        int idx = riwayatPenyakitExists(&DataUser, penyakit);
        if (idx == UNEXISTS){
            printf("\nTidak ditemukan %s dengan riwayat penyakit %s!\n", role, penyakit.data);
            freeString(&penyakit);
            return;
        }

        // Melakukan sortir tergantung pilihan dan urutan
        sortBasedOn(&DataUser, sortChoice, order, role);
        tampilkanPasien(DataUser, "cari_penyakit", UNEXISTS, penyakit.data);
        freeString(&penyakit);
    }
}
