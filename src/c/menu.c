#include "../header/function.h"
#include "../header/creator.h"
#include <stdio.h>

void master_menu(int status, ListUser *DataUser, Denah *rumahSakit)
{
    char input[100];
    char *token;
    String command;
    createString(&command);
    String command2;
    createString(&command2);

    String commandHelp;
    createString(&commandHelp);
    setString(&commandHelp, "help");
    String commandExit;
    createString(&commandExit);
    setString(&commandExit, "exit");
    String(commandLogin);
    createString(&commandLogin);
    setString(&commandLogin, "login");
    String commandLogout;
    createString(&commandLogout);
    setString(&commandLogout, "logout");
    String commandLihatDenah;
    createString(&commandLihatDenah);
    setString(&commandLihatDenah, "lihat_denah");
    String commandLihatRuangan;
    createString(&commandLihatRuangan);
    setString(&commandLihatRuangan, "lihat_ruangan");
    String commandRegister;
    createString(&commandRegister);
    setString(&commandRegister, "register");
    String commandTambahDokter;
    createString(&commandTambahDokter);
    setString(&commandTambahDokter, "tambah_dokter");
    String commandAssignDokter;
    createString(&commandAssignDokter);
    setString(&commandAssignDokter, "assign_dokter");

    int id = -1;
    printf("=======================================================\n");
    printf("|\\ ._ _  _ ._  _     _   |\\/| _ _o _ _ |  |~) _ |_|\n");
    printf("| \\| | |(_)| |(_)\\//(_|  |  |}_(_|(_(_||  |_)(_| _|\n");
    printf("=======================================================\n");
    printf("\n");
    printf("Selamat datang di rumah sakit para nimons, kamu bisa mencoba untuk login terlebih dahulu:\n");
    while (1) {

        printf(">>> ");

        do {
            fgets(input, 101, stdin);
            input[strcspn(input, "\r\n")] = '\0'; // menghilangkan newline
        } while (input[0] == '\0');

        token = strTokenize(input, " ");
        setString(&command, token);
        token = strTokenize(NULL, " ");
        if (token != NULL) {
            setString(&command2, token);
        }
        if (compareInSensitive(command, commandHelp) == 0) {
            
            menu_help(status, *DataUser );
        }
        else if (compareInSensitive(command, commandExit) == 0) {
            exitProgram(DataUser);
            break;
        }
        else if (compareInSensitive(command, commandLogin) == 0 && status == 0) {
            login(DataUser, &status, &id);
        }
        else if (compareInSensitive(command, commandLogout) == 0) {
            logout(&status, &id);
        }
        else if (compareInSensitive(command, commandLihatDenah) == 0) {
            tampilkanDenah(rumahSakit);
        }
        else if (compareInSensitive(command, commandLihatRuangan) == 0) {
            if (command2.data == NULL) {
                printf("Masukkan kode ruangan\n");
            }
            else {
                tampilkanRuangan(rumahSakit, DataUser, command2.data);
            }
        }
        else if (compareInSensitive(command, commandRegister) == 0) {
            if (status == 0) {
                registrasi(DataUser, TRUE);
            }
            else {
                printf("Kamu sudah login, silahkan logout terlebih dahulu\n");
            }
        }
        else if (compareInSensitive(command, commandTambahDokter) == 0) {
            if (status == 1) {
                registrasi(DataUser, FALSE);
            }
            else {
                printf("Kamu bukan manager, tidak dapat mengakses fitur TAMBAH_DOKTER\n");
            }
        }
        else if (compareInSensitive(command, commandAssignDokter) == 0) {
            if (status == 1) {
                assign_dokter(rumahSakit, DataUser);
            }
            else {
                printf("Kamu bukan manager, tidak dapat mengakses fitur ASSIGN_DOKTER\n");
            }
        }
        else {
            printf("waduhh itu apa yaa?\n");
        }
    }
}
