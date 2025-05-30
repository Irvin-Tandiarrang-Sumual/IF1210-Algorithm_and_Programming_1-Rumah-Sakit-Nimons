#include <stdio.h>
#include <stdlib.h>
#include "MAIN_auth.h"

void login (ListUser* DataUser, int* state, int* idPengakses)
{
    // return 0(false), 1(manager), 2(dokter), 3(pasien)
    // Minta input username dan password
    String usrname, pword;
    printf("Username: ");
    printf("\033[5;33m");
    getString(&usrname);
    printf("\033[0m");
    printf("Password: ");
    printf("\033[8;33m");
    getString(&pword);
    printf("\033[0m");
    

    // Cek apakah user sudah ada atau belum
    int idx = userExists(DataUser, usrname);

    *idPengakses = UNEXISTS; // Default (gagal)
    *state = 0; // Default (gagal)
    if (idx == UNEXISTS){
        // Belum terdaftar
        printf("Pengguna dengan nama %s belum terdaftar.\n", usrname.data);
    } else {
        // Sudah terdaftar
        // Cek passwordnya
        if (strcmp(DataUser->buffer[idx].password.data, pword.data) == 0){
            // Password valid
            printf("\033[32m%s Berhasil login.\033[37m\n", usrname.data);
            *idPengakses = DataUser->buffer[idx].id;
            *state = cekRole(DataUser, idx);
        } else {
            // Password ga valid
            printf("\033[31mpassword salah!\033[37m Silahkan login ulang.\n");
        }
    }
    freeString(&usrname);
    freeString(&pword);
}

void registrasi(ListUser* DataUser, boolean pasien){
    // TRUE -> pasien, FALSE -> DOKTER
    // Minta input username & password
    String usrname, pword;
    printf("Username: \033[5;33m");
    getString(&usrname);
    printf("\033[0m");
    printf("Password: \033[5;33m");
    getString(&pword);
    printf("\033[0m");
    // Cekk syntax penulisan nama
    if (!(validateUsernameSyntax(usrname))){
        printf("\033[31mRegistrasi gagal!\033[37m Syntax username tidak valid.\n");
        freeString(&usrname);
        freeString(&pword);
        return;
    }

    // Cek syntax penulisan password
    if (!(validatePasswordSyntax(pword))){
        printf("\033[31mRegistrasi gagal!\033[37m Syntax password tidak valid.\n");
        freeString(&usrname);
        freeString(&pword);
        return;
    }

    // Cari username
    int idx = userExists(DataUser, usrname);
    if (idx != UNEXISTS){
        if (pasien == TRUE){
            printf("\033[31mRegistrasi gagal!\033[37m Pasien dengan username yang sama, %s ,sudah terdaftar.\n", usrname.data);
        } else {
            printf("Sudah ada Dokter bernama \033[36m%s\033[37m!\n", usrname.data);
        }
        return;
    }
    // Create pengguna
    user pengguna;
    createUser(&pengguna);
    pengguna.id = nextIDGenerator(DataUser);
    pengguna.username = usrname;
    pengguna.password = pword;

    if (pasien == TRUE){
        char pas[7] = "pasien";
        String rolePas;
        createString(&rolePas);
        setString(&rolePas, pas);
        pengguna.role = rolePas;
    } else {
        char dok[7] = "dokter";
        String roleDok;
        createString(&roleDok);
        setString(&roleDok, dok);
        pengguna.role = roleDok;
    }

    // Tambahin ke data user
    DataUser->buffer[DataUser->nEff] = pengguna;
    DataUser->nEff++;
    // Balikin biar selalu tersortir
    mergeSortID(DataUser, 0, DataUser->nEff - 1, TRUE);

    if (pasien == TRUE){
        printf("Pasien \033[34m%s\033[37m berhasil ditambahkan!\n", pengguna.username.data);
    } else {
        printf("Dokter \033[36m%s\033[37m berhasil ditambahkan!\n", pengguna.username.data);
    }

}

void logout (int* state, int* idPengakses)
{
    if (*state == 0){
        printf("\033[31mLogout gagal!\033[37m\n");
        printf("Anda belum login, silahkan login terlebih dahulu sebelum melakukan logout\n");
    } else {
        printf("Sampai jumpa!\n");
        *state = 0; // reset belum login
        *idPengakses = UNEXISTS; // belum login
    }
}

void lupa_password(ListUser* DataUser)
{
    // Cek username ada atau ga
    String usrname;
    printf("Username: \033[5;33m");
    getString(&usrname);
    printf("\033[0m");
    // Cari dulu ada atau engga
    int idx = userExists(DataUser, usrname);

    // Kalo ga nemu lgsg balikin
    if (idx == UNEXISTS){
        printf("Username tidak terdaftar\n");
        freeString(&usrname);
        return;
    }

    // Kalo username sudah terdaftar, test kode unik
    String kodeUnik = runLengthEncoding(usrname);
    printf("Kode Unik: ");
    char kodeInput[MAX_STRING];
    scanf("%511s", kodeInput);
    printf("\n");
    if (strcmp(kodeUnik.data, kodeInput) != 0){
        printf("\033[31mKode Unik Salah!\033[37m\n");
        freeString(&kodeUnik);
        freeString(&usrname);
        return;
    }

    // Minta input password
    String pword;
    printf("Password baru: \033[5;33m");
    getString(&pword);
    printf("\033[0m\n");

    if (!(validatePasswordSyntax(pword))){
        printf("\033[31mPenggantian password gagal!\033[37m Syntax password tidak valid.\n");
        freeString(&kodeUnik);
        freeString(&usrname);
        freeString(&pword);
        return;
    }

    // ganti password di database
    setString(&DataUser->buffer[idx].password, pword.data);
    printf("\033[32mPassword berhasil diganti: \n");

    // dealokasi string yang sudah tidak dipakai
    freeString(&kodeUnik);
    freeString(&usrname);
    freeString(&pword);
}