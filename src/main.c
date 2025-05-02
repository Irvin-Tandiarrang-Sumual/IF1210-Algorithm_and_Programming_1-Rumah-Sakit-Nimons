// Include any necessary headers
#include <stdio.h>
#include "header/tes.h"
#include "header/function.h"
#include "header/helpers.h"

#include "string.h"


int main(int argc, char *argv[]) {

    /*Keadaan awal code*/
    int status = 0;

    char string[MAX_READLINE] = "7,user7,pass77,manager,Influenza,,,,,,,,,,,";
    user user1;
    createuser(&user1);
    load_user(string, &user1);
    printf("%d\n", user1.id);
    printf("%s\n", user1.username);
    printf("%s\n", user1.password);
    printf("%s\n", user1.role);
    printf("%s\n", user1.riwayat_penyakit);
    printf("%f\n", user1.suhu_tubuh);
    
    masterMenu(status, user1);
    return 0;
}