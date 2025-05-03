// Include any necessary headers
#include <stdio.h>
#include "header/function.h"
#include "header/helpers.h"

#include "string.h"


int main(int argc, char *argv[]) {

    /*Keadaan awal code*/
    int status = 0;
    user user1;
    ListUser listuser;
    if (loadDataUser("src/file/datafile/user.csv", &listuser)){
        master_menu(status, &listuser);
    }
    
    return 0;

}