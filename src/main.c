#include <stdio.h>
#include "header/function.h"

#include "string.h"


int main() {

    /*Keadaan awal code*/
    int status = 0;
    // user user1;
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