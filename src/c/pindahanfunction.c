#include "../header/file_handler.h"
#include "../header/function.h"
#include "../header/struct.h"
#include <stdio.h>
#include <stdlib.h>

void master_menu(int status, ListUser DataUser, Denah DenahRumahSakit)
{
    int id = 0;
    String command;
    createString(&command);
    String command2;
    createString(&command2);
    char input[101];
    char *token;
    printf("=======================================================\n");
    printf("|\\ ._ _  _ ._  _     _   |\\/| _ _o _ _ |  |~) _ |_|\n");
    printf("| \\| | |(_)| |(_)\\//(_|  |  |}_(_|(_(_||  |_)(_| _|\n");
    printf("=======================================================\n");
    printf("\n");
    printf("Selamat datang di rumah sakit para nimons, kamu bisa mencoba untuk login terlebih dahulu:\n");
    while (1) {
        printf(">>> ");

        do {
            fgets(input, MAX_STRING, stdin);
            input[strcspn(input, "\r\n")] = '\0'; // menghilangkan newline
        } while (input[0] == '\0');

        token = strTokenize(input, " ");
        setString(&command, token);
        token = strTokenize(NULL, " ");
        
        if (token != NULL) {
            setString(&command2, token);
        }

        if (strcmp(stringTolower(&command).data, "help") == 0) {
            menu_help(id, DataUser);
        }
        else if (strcmp(stringTolower(&command).data, "exit") == 0) {
            exitProgram(&DataUser);
            break;
        }
        else if (strcmp(stringTolower(&command).data, "login") == 0 && status <= 0) {
            login(&DataUser, &status, &id);
        }
        else if (strcmp(stringTolower(&command).data, "logout") == 0) {
            logout(&status, &id);
        }
        else if (strcmp(stringTolower(&command).data, "register") == 0) {
            register_pasien(&DataUser);
        }
        else if (strcmp(stringTolower(&command).data, "lupa_password") == 0) {
            lupa_password(&DataUser);
        }
        else if (status == 1) {
            if (strcmp(stringTolower(&command).data, "tambah_dokter") == 0) {
                tambah_dokter(&DataUser);
            }
        }
        else if (status > 0) {
            if (strcmp(stringTolower(&command).data, "lihat_denah") == 0) {
                tampilkanDenah(&DenahRumahSakit);
            }
            else if (strcmp(stringTolower(&command).data, "lihat_ruangan") == 0) {
                tampilkanRuangan(&DenahRumahSakit, &DataUser, command2.data);
            }
        }
    }
}
