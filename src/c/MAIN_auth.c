#include <stdio.h>
#include <stdlib.h>
#include "MAIN_auth.h"

void login (ListUser* DataUser, int* state, int* idPengakses)
{
    // return 0(false), 1(manager), 2(dokter), 3(pasien)
    // Minta input username dan password
    String usrname, pword;
    printf("Username: ");
    getString(&usrname);
    printf("Password: ");
    getString(&pword);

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
            printf("%s Berhasil login.\n", usrname.data);
            *idPengakses = DataUser->buffer[idx].id;
            *state = cekRole(DataUser, idx);
        } else {
            // Password ga valid
            printf("Password salah! Silahkan login ulang.\n");
        }
    }
    freeString(&usrname);
    freeString(&pword);
}

void registrasi(ListUser* DataUser, boolean pasien){
    // TRUE -> pasien, FALSE -> DOKTER
    // Minta input username & password
    String usrname, pword;
    printf("Username: ");
    getString(&usrname);
    printf("Password: ");
    getString(&pword);

    // Cekk syntax penulisan nama
    if (!(validateUsernameSyntax(usrname))){
        printf("Registrasi gagal! Syntax username tidak valid.\n");
        freeString(&usrname);
        freeString(&pword);
        return;
    }

    // Cek syntax penulisan password
    if (!(validatePasswordSyntax(pword))){
        printf("Registrasi gagal! Syntax password tidak valid.\n");
        freeString(&usrname);
        freeString(&pword);
        return;
    }

    // Cari username
    int idx = userExists(DataUser, usrname);
    if (idx != UNEXISTS){
        if (pasien == TRUE){
            printf("Registrasi gagal! Pasien dengan usernama yang sama, %s ,sudah terdaftar.\n", usrname.data);
        } else {
            printf("Sudah ada Dokter bernama %s!\n", usrname.data);
        }
        return;
    }
    // Create pengguna
    user pengguna;
    createUser(&pengguna);
    pengguna.id = DataUser->nEff + 1;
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
        printf("Pasien %s berhasil ditambahkan!\n", pengguna.username.data);
    } else {
        printf("Dokter %s berhasil ditambahkan!\n", pengguna.username.data);
    }

    // Free supaya ga memmory leak
    freeString(&usrname);
    freeString(&pword);
}

void logout (int* state, int* idPengakses)
{
    if (*state == 0){
        printf("Logout gagal!\n");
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
    getString(&usrname);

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
        printf("Kode Unik Salah!\n");
        freeString(&kodeUnik);
        freeString(&usrname);
        return;
    }

    // Minta input password
    String pword;
    printf("Password baru: ");
    getString(&pword);
    printf("\n");

    if (!(validatePasswordSyntax(pword))){
        printf("Penggantian password gagal! Syntax password tidak valid.\n");
        freeString(&kodeUnik);
        freeString(&usrname);
        freeString(&pword);
        return;
    }

    // ganti password di database
    setString(&DataUser->buffer[idx].password, pword.data);
    printf("Password berhasil diganti: \n");

    // dealokasi string yang sudah tidak dipakai
    freeString(&kodeUnik);
    freeString(&usrname);
    freeString(&pword);
}