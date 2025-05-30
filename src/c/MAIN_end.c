#include <stdio.h>
#include <stdlib.h>
#include "MAIN_end.h"

void exitProgram(const char* fileUser, ListUser* DataUser, const char* fileConfig, Denah rumahSakit, HashMapDokterQueue mapDokQue, ListPengobatan dataPengobatan){
    // Nanya mau save atau ga
    char choice;
    printf("Apakah Anda ingin menyimpan data sebelum keluar? (y/n): \033[5;33m");
    scanf(" %c", &choice);
    printf("\033[0m");
    // kalo iya save dulu
    if (choice == 'Y' || choice == 'y'){
        saveFileUser(fileUser, DataUser);
        saveFileConfig(fileConfig, rumahSakit, mapDokQue, dataPengobatan);
        printf("Data berhasil disimpan.\n");
    } else {
        printf("Data tidak disimpan.\n");
    }
    
    printf("Keluar dari program...\n");
}