
#include <stdio.h>
#include <stdlib.h>
#include "header/function.h"

#include "function.h"
void login(ListUser *DataUser, int *state, int *idPengakses)
{
    // return 0(false), 1(manager), 2(dokter), 3(pasien)
    // Minta input username
    char usn[512];
    printf("Username: ");
    scanf("%511s", usn); // Buat prevent overflow

    // Minta input password
    char pw[512];
    printf("Password: ");
    scanf("%511s", pw); // Buat prevent overflow

    String usrname, pword;
    createString(&usrname);
    createString(&pword);
    setString(&usrname, usn);
    setString(&pword, pw);

    printf("ID  | Username  | Password  | Role     | Riwayat Penyakit\n");
    printf("----|-----------|-----------|----------|-----------------\n");
    for (int i = 0; i < DataUser->nEff; i++) {
        const user* u = &DataUser->buffer[i];
        printf("%-3d | %-9s | %-9s | %-8s | %s\n",
               u->id,
               u->username.data,
               u->password.data ? u->password.data : "NULL",
               u->role.data,
               u->riwayat_penyakit.data);
    }
    mergeSortString(DataUser, 0, DataUser->nEff - 1, TRUE, "username");
    printf("\n\n\n\n\n\n\n");
    // Indeks login
    mergeSortString(DataUser, 0, DataUser->nEff - 1, TRUE, "username");
    int idx = binarySearchString(DataUser->buffer, 0, DataUser->nEff - 1, usrname, "username");
    
    // Cek username
    // Cek sudah terdaftar atau belum
    *idPengakses = -1; // Default (gagal)
    *state = 0; // Default (gagal)
    
    printf("SETELAH MERGE SORT\n\n");
    printf("ID  | Username  | Password  | Role     | Riwayat Penyakit\n");
    printf("----|-----------|-----------|----------|-----------------\n");
    for (int i = 0; i < DataUser->nEff; i++) {
        const user* u = &DataUser->buffer[i];
        printf("%-3d | %-9s | %-9s | %-8s | %s\n",
               u->id,
               u->username.data,
               u->password.data ? u->password.data : "NULL",
               u->role.data,
               u->riwayat_penyakit.data);
    }
    if (idx == -1) {
        // Belum terdaftar
        printf("Pengguna dengan nama %s belum terdaftar.\n", usrname.data);
    }
    else {
        // Sudah terdaftar
        // Cek passwordnya
        if (strcmp(DataUser->buffer[idx].password.data, pword.data) == 0) {
            // Password valid
            printf("%s Berhasil login.\n", usrname.data);
            *idPengakses = DataUser->buffer[idx].id;
            *state = cekRole(DataUser, idx);
        }
        else {
            // Password ga valid
            printf("Password salah! Silahkan login ulang.\n");
        }
    }
}

user *get_user_data(ListUser DataUser, const char *username)
{
    for (int i = 0; i < DataUser.nEff; i++) {
        if (strcmp(DataUser.buffer[i].username.data, username) == 0) {
            return &DataUser.buffer[i];
        }
    }
    return NULL;
}
// int Menentukan_Role(){

// }

void register_pasien(ListUser *DataUser)
{
    // Minta input username
    char usn[512];
    printf("Username: ");
    scanf("%511s", usn); // Buat prevent overflow

    // Minta input password
    char pw[512];
    printf("Password: ");
    scanf("%511s", pw); // Buat prevent overflow

    String usrname, pword;
    createString(&usrname);
    createString(&pword);
    setString(&usrname, usn);
    setString(&pword, pw);

    // Cekk syntax penulisan nama
    if (!(validateUsernameSyntax(usrname))) {
        printf("Registrasi gagal! Syntax username tidak valid.\n");
        return;
    }

    // Cek syntax penulisan password
    if (!(validatePasswordSyntax(pword))) {
        printf("Registrasi gagal! Syntax password tidak valid.\n");
        return;
    }

    mergeSortString(DataUser, 0, DataUser->nEff - 1, TRUE, "username"); // Harus Ascending sblm binarySearch
    // Cek sudah terdaftar atau belum
    if ((binarySearchString(DataUser->buffer, 0, DataUser->nEff - 1, usrname, "username")) != -1) {
        // Sudah ada
        printf("Registrasi gagal! Pasien dengan usernama yang sama, %s ,sudah terdaftar.\n", usrname.data);
        return;
    }

    // Create pasiennya
    user pasien;
    createUser(&pasien);
    pasien.id = DataUser->nEff + 1;
    pasien.username = usrname;
    pasien.password = pword;

    // Tambahin ke data user
    DataUser->buffer[DataUser->nEff] = pasien;
    DataUser->nEff++;
    printf("Pasien %s berhasil ditambahkan!\n", pasien.username.data);
}

void logout(int *state, int *idPengakses)
{
    if (*state == 0) {
        printf("Logout gagal!\n");
        printf("Anda belum login, silahkan login terlebih dahulu sebelum melakukan logout\n");
    }
    else {
        printf("Sampai jumpa!\n");
        *state = 0;        // reset belum login
        *idPengakses = -1; // belum login
    }
}

<<<<<<< HEAD
void lupa_password(ListUser* DataUser)
{
    // Cek username ada atau ga
    // kalo salah kasih pesan peringatan
=======
void lupa_password(ListUser *DataUser)
{
    // Cek username ada atau ga
>>>>>>> ec53ecd687aa98fc3e4eabdb47e5dfa0a67030aa
    char usn[512];
    printf("Username: ");
    scanf("%511s", usn);
    String usrname;
<<<<<<< HEAD
    createString(&usrname);
=======
>>>>>>> ec53ecd687aa98fc3e4eabdb47e5dfa0a67030aa
    setString(&usrname, usn);

    // Cari dulu ada atau engga
    mergeSortString(DataUser, 0, DataUser->nEff - 1, TRUE, "username");
    int found = binarySearchString(DataUser->buffer, 0, DataUser->nEff - 1, usrname, "username");
<<<<<<< HEAD
    if (found == -1){
=======
    if (found == -1) {
>>>>>>> ec53ecd687aa98fc3e4eabdb47e5dfa0a67030aa
        printf("Username tidak terdaftar\n");
        return;
    }

    // Kalo username sudah terdaftar, test kode unik
    String kodeUnik = runLengthEncoding(usrname);
    printf("Kode Unik: ");
    char kodeInput[512];
    scanf("%511s", kodeInput);
    printf("\n");
<<<<<<< HEAD
    if (strcmp(kodeUnik.data, kodeInput) != 0){
=======
    if (strcmp(kodeUnik.data, kodeInput) != 0) {
>>>>>>> ec53ecd687aa98fc3e4eabdb47e5dfa0a67030aa
        printf("Kode Unik Salah!\n");
        return;
    }

    // Minta input password
    char pw[512];
    printf("Password baru: ");
    scanf("%511s", pw); // Buat prevent overflow
    printf("\n");
    String pword;
<<<<<<< HEAD
    createString(&pword);
    setString(&pword, pw);
    if (!(validatePasswordSyntax(pword))){
=======
    setString(&pword, pw);
    if (!(validatePasswordSyntax(pword))) {
>>>>>>> ec53ecd687aa98fc3e4eabdb47e5dfa0a67030aa
        printf("Penggantian password gagal! Syntax password tidak valid.\n");
        return;
    }

<<<<<<< HEAD
    // kalo bener
    // Minta input kode unik
    // minta input password
=======
>>>>>>> ec53ecd687aa98fc3e4eabdb47e5dfa0a67030aa
    // ganti password di database
    setString(&DataUser->buffer[found].password, pword.data);
    printf("Password berhasil diganti: \n");

    // dealokasi string yang sudah tidak dipakai
<<<<<<< HEAD
    freeString(&kodeUnik);
    freeString(&usrname);
    freeString(&pword);
}


void menu_help(int status, char* name){
=======
    free(kodeUnik.data);
    free(usrname.data);
    free(pword.data);

}

void menu_help(int status, char *name)
{
>>>>>>> ec53ecd687aa98fc3e4eabdb47e5dfa0a67030aa
    printf("=========== HELP ===========\n");
    if (status == 0) {
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n");
        printf("    1. LOGIN: Masuk ke dalam akun yang sudah terdaftar\n");
        printf("    2. REGISTER: Membuat akun baru\n");
        printf("    3. EXIT: Keluar dari program\n");
    }
    else if (status >= 1 && status <= 3) {
        switch (status) {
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

void master_menu(int status, ListUser *DataUser)
{
    String username;
    printf("=======================================================\n");
    printf("|\\ ._ _  _ ._  _     _   |\\/| _ _o _ _ |  |~) _ |_|\n");
    printf("| \\| | |(_)| |(_)\\//(_|  |  |}_(_|(_(_||  |_)(_| _|\n");
    printf("=======================================================\n");
    printf("\n");
    printf("Selamat datang di rumah sakit para nimons, kamu bisa mencoba untuk login terlebih dahulu:\n");
    while (1) {
        String command;
        printf(">>> ");
        fgets(command.data, 1024, stdin);
        command.data[strcspn(command.data, "\r\n")] = '\0';
        if (strcmp(command.data, "HELP") == 0) {
            menu_help(status, username.data);
        }
        else if (strcmp(command.data, "EXIT") == 0) {
            printf("Keluar dari program...\n");
            break;
        }
        else if (strcmp(command.data, "LOGIN") == 0 && status == 0) {
            login(DataUser, &status, username.data);
        }
        else if (strcmp(command.data, "REGISTER") == 0 && status == 0) {
            register_pasien(DataUser);
        }
        else {
            printf("waduhh itu apa yaa?\n");
        }
    }
}

void denah_rumah_sakit();

void lihat_user();

void cari_user();

void lihat_antrean();

void tambah_dokter();

void diagnosis();

void ngobatin();

void aku_boleh_pulang_ga_dok();

void daftar_check_up();

void antrean_saya();

void minum_obat();

void minum_penawar();

void exitProgram(const char *fileUser, ListUser *DataUser)
{
    // Nanya mau save atau ga
    char choice;
    printf("Apakah Anda ingin menyimpan data sebelum keluar? (y/n): ");
    scanf(" %c", &choice);
    // kalo iya save dulu
    if (choice == 'Y' || choice == 'y') {
        saveFileUser(fileUser, DataUser);
        printf("Data berhasil disimpan.\n");
    }
    else {
        printf("Data tidak disimpan.\n");
    }
    // Free pointer yang dipakai
    freeListUser(DataUser);

    printf("Keluar dari program...\n");
}

void master_menu(int status, ListUser* DataUser){
    char username[100];
    int id = -1;
    printf("=======================================================\n");
    printf("|\\ ._ _  _ ._  _     _   |\\/| _ _o _ _ |  |~) _ |_|\n");
    printf("| \\| | |(_)| |(_)\\//(_|  |  |}_(_|(_(_||  |_)(_| _|\n");
    printf("=======================================================\n");
    printf("\n");
    printf("Selamat datang di rumah sakit para nimons, kamu bisa mencoba untuk login terlebih dahulu:\n");
    while (1){
        char command[100];
        printf(">>> ");
        if (scanf("%99s",command ) != 1){
            printf("Kayanya kamu kebingungan yaa?, coba tulis HELP\n");
        }
        else if (strcmp(command, "HELP") == 0){
            menu_help(status, username);
        }
        else if (strcmp(command, "EXIT") == 0){
            exitProgram(DataUser);
            break;
        }
        else if (strcmp(command, "LOGIN") == 0 && status == 0){
            login(DataUser, &status, &id);
        }
        else if (strcmp(command, "LOGOUT") == 0){
            logout(&status, &id);
        }
        else if (strcmp(command, "REGISTER") == 0){
            if (status == 0){
                register_pasien(DataUser);
            }
            else {
                printf("Kamu sudah login, silahkan logout telebih dahulu\n");
            }
        }

        else{
            printf("waduhh itu apa yaa?\n");
        }
        
    }
}