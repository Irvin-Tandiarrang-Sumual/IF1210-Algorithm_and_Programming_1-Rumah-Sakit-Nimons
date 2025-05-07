#include <stdio.h>
#include "header/function.h"

#include "string.h"


int main() {

    /*Keadaan awal code*/
    int status = 0;
    // user user1;
    ListUser listuser;
    if (loadDataUser("src/file/datafile/user.csv", &listuser)){
        master_menu(status, &listuser);
    }
    return 0;
}