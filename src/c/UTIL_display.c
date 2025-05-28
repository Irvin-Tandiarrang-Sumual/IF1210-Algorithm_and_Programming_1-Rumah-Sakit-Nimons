#include <stdio.h>
#include <stdlib.h>
#include "UTIL_display.h"

void tampilkanHelpBelumLogin(){
    printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n");
    printf("    1. LOGIN: Masuk ke dalam akun yang sudah terdaftar\n");
    printf("    2. REGISTER: Membuat akun baru\n");
    printf("    3. EXIT: Keluar dari program\n");
}

void tampilkanHelpManager(char* name){
    printf("Halo Manager %s. Kenapa kamu memanggil command HELP? Kan kamu manager, tapi yasudahlah kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", name);
    printf("    1. LOGOUT: Keluar dari akun yang sedang digunakan\n");
    printf("    2. TAMBAH_DOKTER: Mendaftarkan dokter baru ke sistem\n");
    printf("    3. ASSIGN_DOKTER: Menugaskan dokter ke suatu ruangan\n");
    printf("    4. LIHAT_DENAH: Menampilkan denah rumah sakit\n");
    printf("    5. LIHAT_RUANGAN: Menampilkan ruangan pada lokasi tertentu \n");
    printf("    6. LIHAT_USER: Melihat lokasi user lain di ruangan\n");
    printf("    7. CARI_USER: Mencari user di suatu ruangan\n");
    printf("    8. LIHAT_SEMUA_ANTRIAN: Menampilkan semua antrian dan ruangan pada rumah sakit\n");
    printf("    9. EXIT: Keluar dari Program\n");
}

void tampilkanHelpDokter(char* name){
    printf("Halo Dokter %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", name);
    printf("    1. LOGOUT: Keluar dari akun yang sedang digunakan\n");
    printf("    2. LIHAT_DENAH: Menampilkan denah rumah sakit\n");
    printf("    3. LIHAT_RUANGAN: Menampilkan ruangan pada lokasi tertentu \n");
    printf("    4. DIAGNOSIS: Melakukan diagnosis penyakit pasien berdasarkan kondisi tubuh pasien\n");
    printf("    5. NGOBATIN: memberi obat kepada pasien secara terurut\n");
    printf("    6. EXIT: Keluar dari Program\n");
}

void tampilkanHelpPasien(char* name){
    printf("Selamat datang, %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", name);
    printf("    1. LOGOUT: Keluar dari akun yang sedang digunakan\n");
    printf("    2. LIHAT_DENAH: Menampilkan denah rumah sakit\n");
    printf("    3. LIHAT_RUANGAN: Menampilkan ruangan pada lokasi tertentu \n");
    printf("    4. DAFTAR_CHECKUP: Mendaftarkan diri untuk pemeriksaan dokter\n");
    printf("    5. PULANGDOK: Menanyakan apakah boleh pulang\n");
    printf("    6. ANTRIAN: Melihat antrean anda sekarang\n");
    printf("    7. MINUM_OBAT: Meminum obat yang diberikan dokter\n");
    printf("    8. PENAWAR: Mengeluarkan obat yang dikonsumsi\n");
    printf("    9. EXIT: Keluar dari Program\n");
}

void tampilkanFootnote(){
    printf("Footnote\n");
    printf("    1. Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n");
    printf("    2. Jangan lupa untuk memasukkan input yang valid\n");
}

void tampilkanPilihanSortir(){
    printf("Urutkan berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf(">>> Pilihan: ");
}
void tampilkanUrutanSortir(){
    printf("\nUrutan sort?\n");
    printf("1. ASC (A-Z)\n");
    printf("2. DESC (Z-A)\n");
    printf(">>> Pilihan: ");
}

void tampilkanUser(ListUser DataUser, char* tugas, int indeks){
    /*tugas bisa cari /*/
    printf("+----+-----------+-----------+------------+\n");
    printf("| ID | Nama      | Role      | Penyakit   |\n");
    printf("+----+-----------+-----------+------------+\n");
    if (strcmp(tugas, "lihat") == 0){
        for (int i = 0; i < DataUser.nEff; i++) { // Menampilkan kecuali manager
            if (strcmp(DataUser.buffer[i].role.data, "manager") != 0) {
                printf("| %-2d | %-9s | %-9s | %-10s |\n", DataUser.buffer[i].id, 
                DataUser.buffer[i].username.data, DataUser.buffer[i].role.data, 
                DataUser.buffer[i].riwayat_penyakit.data);
            }
        }
    } else { // tugasnya "cari" aja
        printf("| %-2d | %-9s | %-9s | %-10s |\n", DataUser.buffer[indeks].id, 
            DataUser.buffer[indeks].username.data, DataUser.buffer[indeks].role.data, 
            DataUser.buffer[indeks].riwayat_penyakit.data);
    }
    printf("+----+-----------+-----------+------------+\n");
}

void tampilkanDokter(ListUser DataUser, char* tugas, int indeks){
    printf("+----+-----------+\n");
    printf("| ID | Nama      |\n");
    printf("+----+-----------+\n");
    if (strcmp(tugas, "lihat") == 0) {
        for (int i = 0; i < DataUser.nEff; i++) {
            if (strcmp(DataUser.buffer[i].role.data, "dokter") == 0){
                printf("| %-2d | %-9s |\n", DataUser.buffer[i].id, DataUser.buffer[i].username.data);
            }
        } 
    } else { // cari
        printf("| %-2d | %-9s |\n", DataUser.buffer[indeks].id, DataUser.buffer[indeks].username.data);
    }
    printf("+----+-----------+\n");
}

void tampilkanPasien(ListUser DataUser, char* tugas, int indeks, char* penyakit){
    printf("+----+-----------+------------+\n");
    printf("| ID | Nama      | Penyakit   |\n");
    printf("+----+-----------+------------+\n");
    if (strcmp(tugas, "lihat") == 0){
        for (int i = 0; i < DataUser.nEff; i++) {
            if (strcmp(DataUser.buffer[i].role.data, "pasien") == 0){
                printf("| %-2d | %-9s | %-10s |\n", DataUser.buffer[i].id, 
                    DataUser.buffer[i].username.data, DataUser.buffer[i].riwayat_penyakit.data);
            }
        }
    } else if (strcmp(tugas, "cari") == 0){
        printf("| %-2d | %-9s | %-10s |\n", DataUser.buffer[indeks].id, 
        DataUser.buffer[indeks].username.data, DataUser.buffer[indeks].riwayat_penyakit.data);
    } else { // tugas = "cari_penyakit"
        for (int i = 0; i < DataUser.nEff; i++) {
            if (strcmp(DataUser.buffer[i].riwayat_penyakit.data, penyakit) == 0
                && strcmp(DataUser.buffer[i].role.data, "pasien") == 0){ // tampilkan pasien aja
                printf("| %-2d | %-9s | %-10s |\n", DataUser.buffer[i].id, 
                    DataUser.buffer[i].username.data, DataUser.buffer[i].riwayat_penyakit.data);
            }
        }
    }
    printf("+----+-----------+------------+\n");
}

void tampilkanPilihanCariUser(char* role){
    printf("Cari berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    if (strcmp(role, "pasien") == 0){
        printf("3. Penyakit\n");
    }
    printf(">>> Pilihan: ");
}