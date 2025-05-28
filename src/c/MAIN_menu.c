#include <stdio.h>
#include <stdlib.h>
#include "MAIN_menu.h"

void menu_help(int status, char* name){
    printf("=========== HELP ===========\n");
    if (status == 0 ){
        tampilkanHelpBelumLogin();
    }else if( status >= 1 && status <= 3){
        switch (status){
        case 1:
            tampilkanHelpManager(name);
            break;
        case 2:
            tampilkanHelpDokter(name);
            break;
        case 3:
            tampilkanHelpPasien(name);
        default:
            break;
        }
    }
    tampilkanFootnote();
}

void master_menu(int status, ListPenyakit* DataPenyakit, ListUser* DataUser, Denah *rumahSakit, 
    HashMapDokterQueue* hashMapDokQue, ListObat* DataObat, ListPengobatan* pengobatan, 
    HashMapPenyakitObat* mapPO)
{   
    /* Masukan Input */
    char input[MAX_INPUT_MASTER_MENU];
    char *token;
    String command;
    createString(&command);
    String command2;
    createString(&command2);
    String commandHelp;

    /* Pembanding Auth */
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
    String commandLupaPassword;
    createString(&commandLupaPassword);
    setString(&commandLupaPassword, "lupa_password");
    String commandRegister;
    createString(&commandRegister);
    setString(&commandRegister, "register");
    

    /* Pembanding Fitur General */
    String commandLihatDenah;
    createString(&commandLihatDenah);
    setString(&commandLihatDenah, "lihat_denah");
    String commandLihatRuangan;
    createString(&commandLihatRuangan);
    setString(&commandLihatRuangan, "lihat_ruangan");
    

    /* Pembanding Fitur Manager */
    String commandLihatUser;
    createString(&commandLihatUser);
    setString(&commandLihatUser, "lihat_user");
    String commandLihatPasien;
    createString(&commandLihatPasien);
    setString(&commandLihatPasien, "lihat_pasien");
    String commandLihatDokter;
    createString(&commandLihatDokter);
    setString(&commandLihatDokter, "lihat_dokter");
    String commandCariUser;
    createString(&commandCariUser);
    setString(&commandCariUser, "cari_user");
    String commandCariPasien;
    createString(&commandCariPasien);
    setString(&commandCariPasien, "cari_pasien");
    String commandCariDokter;
    createString(&commandCariDokter);
    setString(&commandCariDokter, "cari_dokter");
    String commandLihatAntrian;
    createString(&commandLihatAntrian);
    setString(&commandLihatAntrian, "lihat_semua_antrian");
    String commandTambahDokter;
    createString(&commandTambahDokter);
    setString(&commandTambahDokter, "tambah_dokter");
    String commandAssignDokter;
    createString(&commandAssignDokter);
    setString(&commandAssignDokter, "assign_dokter");

    /* Pembanding Fitur Dokter */
    String commandDiagnosis;
    createString(&commandDiagnosis);
    setString(&commandDiagnosis, "diagnosis");
    String commandNgobatin;
    createString(&commandNgobatin);
    setString(&commandNgobatin, "ngobatin");


    /* Pembanding Fitur Pasien */
    String commandAkuBolehPulangGaDok;
    createString(&commandAkuBolehPulangGaDok);
    setString(&commandAkuBolehPulangGaDok, "pulangdok");
    String commandMinumObat;
    createString(&commandMinumObat);
    setString(&commandMinumObat, "minum_obat");
    String commandMinumPenawar;
    createString(&commandMinumPenawar);
    setString(&commandMinumPenawar, "minum_penawar");
    String commandMinumPenawarAlt;
    createString(&commandMinumPenawarAlt);
    setString(&commandMinumPenawar, "penawar");

    String DaftarCheckUp;
    createString(&DaftarCheckUp);
    setString(&DaftarCheckUp, "daftar_checkup");
    String AntrianSaya;
    createString(&AntrianSaya);
    setString(&AntrianSaya, "antrian");
    



    int id = UNEXISTS;
    printf("=======================================================\n");
    printf("|\\ ._ _  _ ._  _     _   |\\/| _ _o _ _ |  |~) _ |_|\n");
    printf("| \\| | |(_)| |(_)\\//(_|  |  |}_(_|(_(_||  |_)(_| _|\n");
    printf("=======================================================\n");
    printf("\n");
    printf("Selamat datang di rumah sakit para nimons, kamu bisa mencoba untuk login terlebih dahulu:\n");
    while (1) {

        printf(">>> ");
        do {
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\r\n")] = '\0'; // menghilangkan newline
        } while (input[0] == '\0');

        token = strTokenize(input, " ");
        setString(&command, token);
        token = strTokenize(NULL, " ");
        if (token != NULL) {
            setString(&command2, token);
        }
        if (compareInSensitive(command, commandHelp) == 0) {
            int idx = binarySearchID(DataUser->buffer, 0, DataUser->nEff - 1, id);
            // kasus kalo ga ketemu idxnya
            if (idx == UNEXISTS){
                menu_help(status, "NOONE");
            } else {
                menu_help(status, DataUser->buffer[idx].username.data);
            }
        }
        else if (compareInSensitive(command, commandExit) == 0) {
            exitProgram("src/file/datafile/user.csv", DataUser, "src/file/datafile/config.txt", *rumahSakit, *hashMapDokQue, *pengobatan);
            break;
        }
        else if (compareInSensitive(command, commandLogin) == 0 && status == 0) {
            login(DataUser, &status, &id);
        }
        else if (compareInSensitive(command, commandLogin) == 0 && status > 0) {
            printf("Kamu sudah login and bisa ketik HELP untuk menampilkan fitur yang bisa dilakukan.\n");
        }
        else if (compareInSensitive(command, commandLogout) == 0) {
            logout(&status, &id);
        }
        else if (compareInSensitive(command, commandLupaPassword) == 0) {
            lupa_password(DataUser);
        }
        else if (compareInSensitive(command, commandLihatDenah) == 0) {
            tampilkanDenah(rumahSakit);
        }
        else if (compareInSensitive(command, commandLihatRuangan) == 0) {
            if (command2.data == NULL) {
                printf("Masukkan kode ruangan\n");
            }
            else {
                tampilkanRuangan(rumahSakit, DataUser, command2.data, *hashMapDokQue, FALSE);
            }
        }
        else if (compareInSensitive(command, commandRegister) == 0 || compareInSensitive(command, commandTambahDokter) == 0) {
            if (status == 0 && compareInSensitive(command, commandRegister) == 0) {
                registrasi(DataUser, TRUE);
                mergeSortID(DataUser, 0, DataUser->nEff - 1, TRUE);
            }
            else if (compareInSensitive(command, commandTambahDokter) == 0){
                if (status == 1){
                    registrasi(DataUser, FALSE);
                    mergeSortID(DataUser, 0, DataUser->nEff - 1, TRUE);
                }
                else {
                    printf("Kamu bukan manager, tidak dapat mengakses fitur TAMBAH_DOKTER\n");
                }
            }
            else {
                printf("Kamu sudah login, silahkan logout terlebih dahulu\n");
            }
        }
        else if (compareInSensitive(command, commandLihatUser) == 0 || compareInSensitive(command, commandLihatPasien) == 0 || compareInSensitive(command, commandLihatDokter) == 0) {
            if (status == 1) {
                char pil[MAX_INPUT_MASTER_MENU];
                if (compareInSensitive(command, commandLihatUser) == 0){
                    strcpy(pil, "user"); 
                }
                if (compareInSensitive(command, commandLihatPasien) == 0){
                    strcpy(pil, "pasien");
                }
                if (compareInSensitive(command, commandLihatDokter) == 0){
                    strcpy(pil, "dokter");
                }
                lihat_user_berdasarkan_role(*DataUser, pil);
            }
            else {
                printf("Kamu bukan manager, tidak dapat mengakses fitur %s\n", command.data);
            }
        }
        else if (compareInSensitive(command, commandCariUser) == 0 || compareInSensitive(command, commandCariPasien) == 0 || compareInSensitive(command, commandCariDokter) == 0) {
            if (status == 1) { 
                char pil[MAX_INPUT_MASTER_MENU];
                if (compareInSensitive(command, commandCariUser) == 0) {
                    strcpy(pil, "user"); 
                } 
                else if (compareInSensitive(command, commandCariPasien) == 0) {
                    strcpy(pil, "pasien");
                } 
                else if (compareInSensitive(command, commandCariDokter) == 0) {
                    strcpy(pil, "dokter");
                }
                cari_user(*DataUser, pil);
            } else {
                printf("Kamu bukan manager, tidak dapat mengakses fitur %s\n", command.data);
            }
        }
        else if (compareInSensitive(command, commandLihatAntrian) == 0) {
            if (status == 1) {
                lihat_antrean(*rumahSakit, *DataUser, *hashMapDokQue);
            }
            else {
                printf("Kamu bukan manager, tidak dapat mengakses fitur LIHAT_SEMUA_ANTRIAN\n");
            }
        }
        else if (compareInSensitive(command, commandAssignDokter) == 0) {
            if (status == 1) {
                assignDokter(rumahSakit, DataUser, hashMapDokQue);
            }
            else {
                printf("Kamu bukan manager, tidak dapat mengakses fitur ASSIGN_DOKTER\n");
            }
        }
        else if (compareInSensitive(command, commandDiagnosis) == 0) {
            if (status == 2) { // hanya dokter
                diagnosis(id, DataUser, *DataPenyakit, hashMapDokQue, pengobatan);
            } else {
                printf("Hanya dokter yang dapat menggunakan fitur DIAGNOSIS\n");
            }
        }
        else if (compareInSensitive(command, commandNgobatin) == 0) {
            if (status == 2) { // hanya dokter
                ngobatin(id, *DataUser, *mapPO, *DataObat, pengobatan, hashMapDokQue, *DataPenyakit);
            } else {
                printf("Hanya dokter yang dapat menggunakan fitur NGOBATIN\n");
            }
        }
        else if (compareInSensitive(command, commandAkuBolehPulangGaDok) == 0) {
            if (status == 3) { // hanya pasien
                aku_boleh_pulang_ga_dok(*rumahSakit,DataUser, id, pengobatan, hashMapDokQue, mapPO, *DataObat);
            } else {
                printf("Hanya pasien yang dapat menggunakan fitur PULANGDOK\n");
            }
        }
        else if (compareInSensitive(command, DaftarCheckUp) == 0) {
            if (status == 3) { // hanya pasien
                daftar_check_up(id, DataUser, *rumahSakit, hashMapDokQue);
            } else {
                printf("Hanya pasien yang dapat menggunakan fitur DAFTAR_CHECKUP\n");
            }
        }
        else if (compareInSensitive(command, AntrianSaya) == 0) {
            if (status == 3) { // hanya pasien
                antrean_saya(id, *rumahSakit, *hashMapDokQue, *DataUser);
            } else {
                printf("Hanya pasien yang dapat menggunakan fitur ANTRIAN\n");
            }
        }
        else if (compareInSensitive(command, commandMinumObat) == 0) {
            if (status == 3) { // hanya pasien
                minum_obat(pengobatan, id, DataObat);
            } else {
                printf("Hanya pasien yang dapat menggunakan fitur MINUM_OBAT\n");
            }
        }
        else if (compareInSensitive(command, commandMinumPenawar) == 0 || compareInSensitive(command, commandMinumPenawarAlt) == 0) {
            if (status == 3) { // hanya pasien
                minum_penawar(pengobatan, id, DataObat);
            } else {
                printf("Hanya pasien yang dapat menggunakan fitur MINUM_PENAWAR\n");
            }
        }
        else {
            printf("waduhh itu apa yaa?\n");
        }
    }

    freeString(&command);
    freeString(&command2);
    freeString(&commandHelp);
    freeString(&commandExit);
    freeString(&commandLogin);
    freeString(&commandLogout);
    freeString(&commandLupaPassword);

    freeString(&commandLihatDenah);
    freeString(&commandLihatRuangan);

    freeString(&commandRegister);
    freeString(&commandLihatUser);
    freeString(&commandLihatPasien);
    freeString(&commandLihatDokter);
    freeString(&commandCariUser);
    freeString(&commandCariPasien);
    freeString(&commandCariDokter);
    
    freeString(&commandLihatAntrian);
    freeString(&commandTambahDokter);
    freeString(&commandAssignDokter);
    freeString(&commandDiagnosis);
    freeString(&commandNgobatin);
    freeString(&commandAkuBolehPulangGaDok);
    freeString(&commandMinumObat);
    freeString(&commandMinumPenawar);
    freeString(&commandMinumPenawarAlt);
    freeString(&DaftarCheckUp);
    freeString(&AntrianSaya);
}