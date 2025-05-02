#ifndef FUNCTION_H
#define FUNCTION_H

#include "struct.h"
#include <stdio.h>

int login (manager manager, ListDokter dokter, ListPasien pasien);

void register_pasien(ListPasien* pasien);

void logout(int status);

void lupa_password(manager* manager, ListDokter* dokter, ListPasien* pasien);

void* menu_help(int status, char *name ){
    printf("=========== HELP ===========\n");
    if (status == 0 ){
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n");
        printf("    1. LOGIN: Masuk ke dalam akun yang sudah terdaftar\n");
        printf("    2. REGISTER: Membuat akun baru\n");
        printf("    3. EXIT: Keluar dari program\n");
    }else if( status >= 1 && status < 4){
        switch (status){
        case 1:
            printf("Halo Manager %s. Kenapa kamu memanggil command HELP? Kan kamu manager, tapi yasudahlah kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", name);
            printf("    1. LOGOUT: Keluar dari akun yang sedang digunakan\n");
            printf("    2. TAMBAH_DOKTER: Mendaftarkan dokter baru ke sistem\n");
            printf("    3. LIHAT_USER: Melihat lokasi user lain di ruangan\n");
            printf("    4. CARI_USER: Mencari user di suatu ruangan\n");
            printf("    5. EXIT: Keluar dari Program\n");
            break;
        
        case 2:
            printf("Halo Dokter %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", name);
            printf("    1. LOGOUT: Keluar dari akun yang sedang digunakan\n");
            printf("    2. DIAGNOSIS: Melakukan diagnosis penyakit pasien berdasarkan kondisi tubuh pasien\n");
            printf("    3. NGOBATIN: memberi obat kepada pasien secara terurut\n");
            printf("    4. EXIT: Keluar dari Program\n");
            break;
        case 3:
            printf("Selamat datang, %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", name);
            printf("    1. LOGOUT: Keluar dari akun yang sedang digunakan\n");
            printf("    2. DAFTAR_CHECKUP: Mendaftarkan diri untuk pemeriksaan dokter\n");
            printf("    3. PULANGDOK: Menanyakan apakah boleh pulang\n");
            printf("    4. ANTRIAN: Melihat antrean anda sekarang\n");
            printf("    5. MINUM_OBAT: Meminum obat yang diberikan dokter\n");
            printf("    6. PENAWAR: Mengeluarkan obat yang dikonsumsi\n");
            printf("    7. EXIT: Keluar dari Program\n");
        default:
            break;
        }
    }
    printf("Footnote\n");
    printf("    1. Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n");
    printf("    2. Jangan lupa untuk memasukkan input yang valid\n");
}


void denah_rumah_sakit ();

void lihat_user();

void cari_user();

void lihat_antrean();

void tambah_dokter();

void diagnosis ();

void ngobatin ();

void aku_boleh_pulang_ga_dok();

void daftar_check_up();

void antrean_saya();

void minum_obat();

void minum_penawar();


void masterMenu(int status, user DataUser){
    printf("=======================================================\n");
    printf("|\\ ._ _  _ ._  _     _   |\\/| _ _o _ _ |  |~) _ |_|\n");
    printf("| \\| | |(_)| |(_)\\//(_|  |  |}_(_|(_(_||  |_)(_| _|\n");
    printf("=======================================================\n");
    printf("\n");
    printf("Selamat datang di rumah sakit para nimons, kamu bisa mencoba untuk login terlebih dahulu:\n");
    while (1){
        char command[MAX_STRING];
        printf(">>> ");
        if (scanf("%99s",command ) != 1){
            printf("Kayanya kamu kebingungan yaa?, coba tulis HELP\n");
        }
        if (strcmp(command, "HELP") == 0){
            menu_help(status, DataUser.username);
        } else if(strcmp(command, "EXIT") == 0){
            printf("Keluar dari program...\n");
            break;
        }else{
            printf("waduhh itu apa yaa?\n");
        }
        
    }
}

void exitprogram(manager manager, ListDokter *dokter, ListPasien *pasien);

#endif
