#include <stdio.h>
#include <stdlib.h>
#include "MAIN_end.h"

void exitProgram(const char* fileUser, ListUser* DataUser){
    // Nanya mau save atau ga
    char choice;
    printf("Apakah Anda ingin menyimpan data sebelum keluar? (y/n): ");
    scanf(" %c", &choice);
    // kalo iya save dulu
    if (choice == 'Y' || choice == 'y'){
        saveFileUser(fileUser, DataUser);
        printf("Data berhasil disimpan.\n");
    } else {
        printf("Data tidak disimpan.\n");
    }
    // Free pointer yang dipakai
    freeListUser(DataUser);
    
    printf("Keluar dari program...\n");
}