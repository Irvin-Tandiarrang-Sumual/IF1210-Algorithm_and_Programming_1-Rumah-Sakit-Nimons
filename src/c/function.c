#include "../header/struct.h"
#include "../header/helpers.h"
#include <stdio.h>
int login(ListUser DataUser, int *state, char *username) {
    char user[MAX_STRING];
    char password[MAX_STRING];
    printf("Username: ");
    scanf("%s", user);
    printf("Password: ");
    scanf("%s", password);

    if (!validasiNama(user)) {
        printf("Username hanya boleh huruf!\n");
        *state = 0;
        return 0;
    }

    for (int k = 0; user[k]; k++) {
        user[k] = toLower(user[k]);
    }

    int len = DataUser.nEff;
    int i = 0;
    while (i < len && strcmp(DataUser.buffer[i].username.data, user) != 0) {
        i++;
    }
    
    if (i >= len) {
        printf("Username tidak ditemukan\n");
        *state = 0;
        return 0;
    }
    
    if (strcmp(password, DataUser.buffer[i].password.data) != 0) {
        printf("Password salah\n");
        *state = 0;
        return 0;
    }
    
    // Login berhasil
    strcpy(username, DataUser.buffer[i].username.data);
    
    if (strcmp(DataUser.buffer[i].role.data, "manager") == 0) {
        printf("Selamat pagi manager %s\n", DataUser.buffer[i].username.data);
        *state = 1;
    } else if (strcmp(DataUser.buffer[i].role.data, "dokter") == 0) {
        printf("Selamat pagi dokter %s\n", DataUser.buffer[i].username.data);
        *state = 2;
    } else if (strcmp(DataUser.buffer[i].role.data, "pasien") == 0) {
        printf("Selamat pagi, %s apa keluhan anda?\n", DataUser.buffer[i].username.data);
        *state = 3;
    }
    
    return 1;
}

user* get_user_data(ListUser DataUser, const char *username) {
    for (int i = 0; i < DataUser.nEff; i++) {
        if (strcmp(DataUser.buffer[i].username.data, username) == 0) {
            return &DataUser.buffer[i];
        }
    }
    return NULL;
}
int Menentukan_Role(){

}


// void register_pasien(ListUser* DataUser)
// {
//     String username, password;
//     // Minta input username
//     printf("Masukkan username: ");
//     scanf("%s", username.data);
//     // Minta input password
//     printf("Masukkan password: ");
//     scanf("%s", password.data);
//     printf("\n");
//     // Cek ada/ga di arr_pasien && cek syntax keduanya
//     int found = 0;
//     ListUser dataUser;
//     loadDataUser("user.csv", &dataUser);
//     char *cari = username.data;
//     for (int i = 0; i < dataUser.nEff; i++) {
//         if (strcmp(dataUser.buffer[i].username.data, cari) == 0) {
//             found = 1;
//             break;
//         }
//     }
//     if (found){
//         printf("Registrasi gagal! Pasien dengan nama %s sudah terdaftar.\n", username.data);
//     }
//     else {
//         if (validasi_syntax_username(username) && validasi_syntax_password(password)){
//             // Create pasiennya
//             user pas;
//             createUser(&pas);
//             // Tambahin ke arr_pasien[]
//             char line[256];
//             sprintf(line, "0,%s,%s,pasien,0,0,0,0,0,0,0,0,0,0,0,0", username.data, password.data);
//             load_user(line, &pas);
            
//             printf("Pasien %s berhasil ditambahkan!\n", username.data);
//         }
//     }
// }

void logout (int *state, char *username)
{
    if (*state == 0) {
        printf("Logout gagal!\n");
        printf("Anda belum login, silahkan login terlebih dahulu sebelum melakukan logout\n");
    }
    else {
        printf("Sampai jumpa!\n");
        *state = 0;
        username[0] = '\0';
    }
    // status = 0 (false), = 1 (manager), = 2 (dokter), 3 (pasien)
    // Kalo ga 0, ga bs logout
}

void lupa_password(ListUser* DataUser)
{
    // Cek username ada atau ga
    // kalo salah kasih pesan peringatan

    // kalo bener
    // Minta input kode unik
    // minta input password
    // ganti password di database
}

void menu_help(int status, const char *username, ListUser DataUser ){
    printf("=========== HELP ===========\n");
    if (status == 0 ){
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n");
        printf("    1. LOGIN: Masuk ke dalam akun yang sudah terdaftar\n");
        printf("    2. REGISTER: Membuat akun baru\n");
        printf("    3. EXIT: Keluar dari program\n");
    }else if( status >= 1 && status < 4){
        user *current_user = get_user_data(DataUser, username);
        if (!current_user) {
            printf("Error: User data not found\n");
            return;
        }

        const char *role_name = current_user->role.data;
        const char *name = current_user->username.data;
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

void master_menu(int status, ListUser DataUser){
    char username[MAX_STRING];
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
            int len = DataUser.nEff;
            int i = 0;
            menu_help(status, username, DataUser);
        } else if(strcmp(command, "EXIT") == 0){
            printf("Keluar dari program...\n");
            break;
        }  else if (strcmp(command, "LOGIN") == 0 && status == 0){
            login(DataUser, &status, username);
            continue;
        }  else if (strcmp(command, "LOGOUT") == 0) {
            logout(&status, username);
        }
        else{
            printf("waduhh itu apa yaa?\n");
        }
        
    }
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

void exitprogram(ListUser* DataUser)
{
    // Nanya mau save atau ga
    // kalo ga, lgsg keluar aja
    // kalo
}
