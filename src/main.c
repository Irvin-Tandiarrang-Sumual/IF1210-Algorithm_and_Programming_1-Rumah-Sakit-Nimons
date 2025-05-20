#include <stdio.h>
#include "header/function.h"
#include "menu.h"

#include "string.h"


int main() {

    /*Keadaan awal code*/
    int status = 0;
    // user user1;
    printf("Mencoba membuka file: %s\n", "src/file/datafile/config.txt");
    FILE *test = fopen("src/file/datafile/config.txt", "r");
    if (test == NULL) {
        perror("Error membuka file config.txt");
    } else {
        printf("File berhasil dibuka\n");
        fclose(test);
    }
    ListUser listuser;
    Denah rumahSakit;
    if (loadDataUser("src/file/datafile/user.csv", &listuser) && loadFileConfig("src/file/datafile/config.txt", &rumahSakit)){
        master_menu(status, &listuser, &rumahSakit);
    }
    else {
        printf("GABISA JALAN");
    }
    return 0;
}