#include <stdio.h>
#include <stdlib.h>
#include "UTIL_display.h"

void tampilkanHelpBelumLogin(){
    printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n");
    printf("    1. \33[3mLOGIN\033[0m: Masuk ke dalam akun yang sudah terdaftar\n");
    printf("    2. \33[3mREGISTER\033[0m: Membuat akun baru\n");
    printf("    3. \33[3mEXIT\033[0m: Keluar dari program\n");
}

void tampilkanHelpManager(char* name){
    printf("Halo Manager \033[1;35m%s\033[0m. Kenapa kamu memanggil command \33[3mHELP\33[0m? Kan kamu manager, tapi yasudahlah kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", name);
    printf("    1. \33[3mLOGOUT\33[0m: Keluar dari akun yang sedang digunakan\n");
    printf("    2. \33[3mTAMBAH_DOKTER\33[0m: Mendaftarkan dokter baru ke sistem\n");
    printf("    3. \33[3mASSIGN_DOKTER\33[0m: Menugaskan dokter ke suatu ruangan\n");
    printf("    4. \33[3mLIHAT_DENAH\33[0m: Menampilkan denah rumah sakit\n");
    printf("    5. \33[3mLIHAT_RUANGAN\33[0m: Menampilkan ruangan pada lokasi tertentu \n");
    printf("    6. \33[3mLIHAT_USER\33[0m: Melihat lokasi user lain di ruangan\n");
    printf("    7. \33[3mCARI_USER\33[0m: Mencari user di suatu ruangan\n");
    printf("    8. \33[3mLIHAT_SEMUA_ANTRIAN\33[0m: Menampilkan semua antrian dan ruangan pada rumah sakit\n");
    printf("    9. \33[3mEXIT\33[0m: Keluar dari Program\n");
}

void tampilkanHelpDokter(char* name){
    printf("Halo Dokter \033[1;36m%s\033[0m. Kamu memanggil command \33[3mHELP\33[0m. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", name);
    printf("    1. \33[3mLOGOUT\33[0m: Keluar dari akun yang sedang digunakan\n");
    printf("    2. \33[3mLIHAT_DENAH\33[0m: Menampilkan denah rumah sakit\n");
    printf("    3. \33[3mLIHAT_RUANGAN\33[0m: Menampilkan ruangan pada lokasi tertentu \n");
    printf("    4. \33[3mDIAGNOSIS\33[0m: Melakukan diagnosis penyakit pasien berdasarkan kondisi tubuh pasien\n");
    printf("    5. \33[3mNGOBATIN\33[0m: memberi obat kepada pasien secara terurut\n");
    printf("    6. \33[3mEXIT\33[0m: Keluar dari Program\n");
}

void tampilkanHelpPasien(char* name){
    printf("Selamat datang, \033[1;34m%s\033[0m. Kamu memanggil command \33[3mHELP\33[0m. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", name);
    printf("    1. \33[3mLOGOUT\33[0m: Keluar dari akun yang sedang digunakan\n");
    printf("    2. \33[3mLIHAT_DENAH\33[0m: Menampilkan denah rumah sakit\n");
    printf("    3. \33[3mLIHAT_RUANGAN\33[0m: Menampilkan ruangan pada lokasi tertentu \n");
    printf("    4. \33[3mDAFTAR_CHECKUP\33[0m: Mendaftarkan diri untuk pemeriksaan dokter\n");
    printf("    5. \33[3mPULANGDOK: Menanyakan apakah boleh pulang\n");
    printf("    6. \33[3mANTRIAN\33[0m: Melihat antrean anda sekarang\n");
    printf("    7. \33[3mMINUM_OBAT\33[0m: Meminum obat yang diberikan dokter\n");
    printf("    8. \33[3mPENAWAR\33[0m: Mengeluarkan obat yang dikonsumsi\n");
    printf("    9. \33[3mEXIT\33[0m: Keluar dari Program\n");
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
    printf(">>> Pilihan: \033[5;33m");
}
void tampilkanUrutanSortir(){
    printf("\nUrutan sort?\n");
    printf("1. ASC (A-Z)\n");
    printf("2. DESC (Z-A)\n");
    printf(">>> Pilihan: \033[5;33m");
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