#include "header/function.h"
#include <stdio.h>
#include <stdlib.h>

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

    mergeSortString(DataUser, 0, DataUser->nEff - 1, TRUE, "username");
    // Indeks login
    int idx = binarySearchString(DataUser->buffer, 0, DataUser->nEff - 1, usrname, "username");

    // Cek username
    // Cek sudah terdaftar atau belum
    *idPengakses = -1; // Default (gagal)
    *state = 0;        // Default (gagal)

    if (idx == -1) {
        // Belum terdaftar
        printf("Pengguna dengan nama %s belum terdaftar.\n", usrname.data);
    }
    else {
        // Sudah terdaftar
        // Cek passwordnya
        if (strcmp(DataUser->buffer[idx].password.data, pword.data) == 0) {
            // Password valid
            if (strcmp(DataUser->buffer[idx].role.data, "pasien") == 0) {
                printf("Selamat pagi %s! Ada keluhan apa?\n", usrname.data);
            }
            else if (strcmp(DataUser->buffer[idx].role.data, "dokter") == 0) {
                printf("Selamat pagi dokter %s!\n", usrname.data);
            }
            else if (strcmp(DataUser->buffer[idx].role.data, "manager") == 0) {
                printf("Selamat pagi manager %s!\n", usrname.data);
            }
            *idPengakses = DataUser->buffer[idx].id;
            *state = cekRole(DataUser, idx);
        }
        else {
            // Password ga valid
            printf("Password salah! Silahkan login ulang.\n");
        }
    }
}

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

    mergeSortString(DataUser, 0, DataUser->nEff - 1, TRUE, "username");

    // Cek sudah terdaftar atau belum
    if ((binarySearchString(DataUser->buffer, 0, DataUser->nEff - 1, usrname, "username")) != -1) {
        // Sudah ada
        printf("Registrasi gagal! Pasien dengan usernama yang sama, %s ,sudah terdaftar.\n", usrname.data);
        return;
    }

    // Create pasiennya
    user pasien;
    String pas;
    createString(&pas);
    pas.data = "pasien";
    createUser(&pasien);
    pasien.id = DataUser->nEff + 1;
    pasien.username = usrname;
    pasien.password = pword;
    pasien.role = pas;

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

void lupa_password(ListUser *DataUser)
{
    // Cek username ada atau ga
    // kalo salah kasih pesan peringatan
    char usn[512];
    printf("Username: ");
    scanf("%511s", usn);
    String usrname;
    createString(&usrname);
    setString(&usrname, usn);

    // Cari dulu ada atau engga
    mergeSortString(DataUser, 0, DataUser->nEff - 1, TRUE, "username");
    int found = binarySearchString(DataUser->buffer, 0, DataUser->nEff - 1, usrname, "username");
    if (found == -1) {
        printf("Username tidak terdaftar\n");
        return;
    }

    // Kalo username sudah terdaftar, test kode unik
    String kodeUnik = runLengthEncoding(usrname);
    printf("Kode Unik: ");
    char kodeInput[512];
    scanf("%511s", kodeInput);
    printf("\n");
    if (strcmp(kodeUnik.data, kodeInput) != 0) {
        printf("Kode Unik Salah!\n");
        return;
    }

    // Minta input password
    char pw[512];
    printf("Password baru: ");
    scanf("%511s", pw); // Buat prevent overflow
    printf("\n");
    String pword;
    createString(&pword);
    setString(&pword, pw);
    if (!(validatePasswordSyntax(pword))) {
        printf("Penggantian password gagal! Syntax password tidak valid.\n");
        return;
    }

    // kalo bener
    // Minta input kode unik
    // minta input password
    // ganti password di database
    setString(&DataUser->buffer[found].password, pword.data);
    printf("Password berhasil diganti: \n");

    // dealokasi string yang sudah tidak dipakai
    freeString(&kodeUnik);
    freeString(&usrname);
    freeString(&pword);
}

void menu_help(int id, ListUser DataUser)
{
    mergeSortID(&DataUser, 0, DataUser.nEff, TRUE);
    int idx = -1;
    int status = -1;
    if (id > 0) {
        idx = binarySearchID(DataUser.buffer, 0, DataUser.nEff, id);
        status = cekRole(&DataUser, idx);
    }

    printf("=========== HELP ===========\n");
    if (status <= 0) {
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n");
        printf("    1. LOGIN: Masuk ke dalam akun yang sudah terdaftar\n");
        printf("    2. REGISTER: Membuat akun baru\n");
        printf("    3. EXIT: Keluar dari program\n");
    }
    else if (status >= 1 && status <= 3) {
        switch (status) {
            case 1:
                printf("Halo Manager %s. Kenapa kamu memanggil command HELP? Kan kamu manager, tapi yasudahlah kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", DataUser.buffer[idx].username.data);
                printf("    1. LOGOUT: Keluar dari akun yang sedang digunakan\n");
                printf("    2. TAMBAH_DOKTER: Mendaftarkan dokter baru ke sistem\n");
                printf("    3. LIHAT_USER: Melihat lokasi user lain di ruangan\n");
                printf("    4. CARI_USER: Mencari user di suatu ruangan\n");
                printf("    5. EXIT: Keluar dari Program\n");
                break;

            case 2:
                printf("Halo Dokter %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", DataUser.buffer[idx].username.data);
                printf("    1. LOGOUT: Keluar dari akun yang sedang digunakan\n");
                printf("    2. DIAGNOSIS: Melakukan diagnosis penyakit pasien berdasarkan kondisi tubuh pasien\n");
                printf("    3. NGOBATIN: memberi obat kepada pasien secara terurut\n");
                printf("    4. EXIT: Keluar dari Program\n");
                break;
            case 3:
                printf("Selamat datang, %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", DataUser.buffer[idx].username.data);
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

void tampilkanDenah(Denah *denah)
{
    printf("\n");
    // Print header kolom
    printf("   ");
    for (int i = 1; i <= denah->kolom; i++) {
        printf("%3d  ", i);
    }
    printf("\n");

    // Print garis pembatas atas
    printf("  +");
    for (int i = 0; i < denah->kolom; i++) {
        printf("----+");
    }
    printf("\n");

    // Print isi denah
    for (int i = 0; i < denah->baris; i++) {
        // Label baris (A, B, C, ...)
        printf("%c |", 'A' + i);

        for (int j = 0; j < denah->kolom; j++) {
            int idx = i * denah->kolom + j;
            if (denah->ruangan[idx].dokterID != 0) {
                printf(" %c%d |", 'A' + i, j + 1);
            }
            else {
                printf("     |");
            }
        }
        printf("\n");

        // Print garis pembatas bawah
        printf("  +");
        for (int j = 0; j < denah->kolom; j++) {
            printf("----+");
        }
        printf("\n");
    }
}

void tampilkanRuangan(Denah *denah, ListUser *dataUser, char *ruanganInput)
{
    // Parse input ruangan (format A1, B2, etc)
    char baris = ruanganInput[0];
    int kolom = atoi(ruanganInput + 1);

    // Validasi input
    if (baris < 'A' || baris > 'A' + denah->baris - 1 ||
        kolom < 1 || kolom > denah->kolom) {
        printf("Ruangan tidak valid!\n");
        return;
    }

    // Siapin ruangan yang mo ditampilin
    int idx = (baris - 'A') * denah->kolom + (kolom - 1);
    Ruangan *ruangan = &denah->ruangan[idx];

    printf("\n--- Detail Ruangan %s ---\n", ruanganInput);
    printf("Kapasitas : %d\n", denah->kapasitas);

    // Cari data dokter
    if (ruangan->dokterID != 0) {
        int idxDokter = binarySearchID(dataUser->buffer, 0, dataUser->nEff - 1, ruangan->dokterID);
        if (idxDokter != -1) {
            printf("Dokter : %s\n", dataUser->buffer[idxDokter].username.data);
        }
    }
    else {
        printf("Dokter : -\n");
    }

    // Tampilkan pasien
    printf("Pasien di dalam ruangan:\n");
    if (ruangan->jumlahPasien > 0) {
        for (int i = 0; i < ruangan->jumlahPasien; i++) {
            int idxPasien = binarySearchID(dataUser->buffer, 0, dataUser->nEff - 1, ruangan->pasienID[i]);
            if (idxPasien != -1) {
                printf("  %d. %s\n", i + 1, dataUser->buffer[idxPasien].username.data);
            }
            else {
                printf("  %d. (ID %d tidak ditemukan)\n", i + 1, ruangan->pasienID[i]);
            }
        }
    }
    else {
        printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
    }
    printf("---\n");
}

void lihat_user();

void cari_user();

void lihat_antrean();

void tambah_dokter(ListUser *DataUser)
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

    mergeSortString(DataUser, 0, DataUser->nEff - 1, TRUE, "username");

    // Cek sudah terdaftar atau belum
    if ((binarySearchString(DataUser->buffer, 0, DataUser->nEff - 1, usrname, "username")) != -1) {
        // Sudah ada
        printf("Sudah ada Dokter bernama %s!\n", usrname.data);
        return;
    }

    // Create pasiennya
    user dokter;
    String dokt;
    createString(&dokt);
    dokt.data = "dokter";
    createUser(&dokter);
    dokter.id = DataUser->nEff + 1;
    dokter.username = usrname;
    dokter.password = pword;
    dokter.role = dokt;

    // Tambahin ke data user
    DataUser->buffer[DataUser->nEff] = dokter;
    DataUser->nEff++;
    printf("Dokter %s berhasil ditambahkan!\n", dokter.username.data);
}

void assign_dokter(Denah *rumahSakit, ListUser *DataUser)
{
    // return 0(false), 1(manager), 2(dokter), 3(pasien)
    // Minta input username
    char usn[512];
    printf("Username: ");
    scanf("%511s", usn); // Buat prevent overflow

    // Minta input ruangan
    char rom[512];
    printf("Ruangan: ");
    scanf("%511s", rom); // Buat prevent overflow

    String usrname, ruangan;
    createString(&usrname);
    createString(&ruangan);
    setString(&usrname, usn);
    setString(&ruangan, rom);

    // Ubah Ruangan ke ID Ruangan (A3 -> 3)
    int room = kodeRuanganKeId(rumahSakit, ruangan.data);

    // Cari id Dokter
    mergeSortString(DataUser, 0, DataUser->nEff - 1, TRUE, "username");
    int idx = binarySearchString(DataUser->buffer, 0, DataUser->nEff - 1, usrname, "username");
    int dokter_id = DataUser->buffer[idx].id;

    int found = -1;
    for (int i = 0; i < rumahSakit->baris * rumahSakit->kolom; i++) {
        if (rumahSakit->ruangan[i].dokterID == dokter_id) {
            found = i;
            break;
        }
    }
    mergeSortID(DataUser, 0, DataUser->nEff - 1, TRUE);
    int DokterNow = binarySearchID(DataUser->buffer, 0, DataUser->nEff - 1, rumahSakit->ruangan[room].dokterID);

    // Kasus 1: Ruangan Kosong dan dokter belum di assign di ruang manapun
    if (rumahSakit->ruangan[room].dokterID == -1 && found == -1) {
        rumahSakit->ruangan[room].dokterID = dokter_id;
        printf("Dokter %s berhasil diassign ke ruangan %s!\n", usrname.data, ruangan.data);
    }
    // Kasus 2: Ruangan kosong tapi dokter sudah diassign di ruang lain
    else if (rumahSakit->ruangan[room].dokterID == -1 && found != -1) {
        String str = idKeKodeRuangan(rumahSakit, found);
        printf("Dokter %s sudah diassign ke ruangan %s!\n", usrname.data, str.data);
    }
    // Kasus 3: Ruangan tidak kosong dan dokter belum diassign
    else if (rumahSakit->ruangan[room].dokterID != -1 && found == -1) {
        printf("Ruangan %s sudah ditempati oleh dokter %s!\n", ruangan.data, DataUser->buffer[DokterNow].username.data);
        printf("Silakan cari ruangan lain untuk dokter %s.\n", usrname.data);
    }
    // Kasus 4: Ruangan tidak kosong dan dokter sudah diassign di ruang lain
    else if (rumahSakit->ruangan[room].dokterID != -1 && found != -1) {
        String str = idKeKodeRuangan(rumahSakit, found);
        printf("Dokter %s sudah menempati ruangan %s!\n", usrname.data, str.data);
        printf("Ruangan %s juga sudah ditempati oleh dokter %s!\n", ruangan.data, DataUser->buffer[DokterNow].username.data);
    }
}
void diagnosis();

void ngobatin();

void aku_boleh_pulang_ga_dok();

void daftar_check_up();

void antrean_saya();

void minum_obat();

void minum_penawar();

void exitProgram(ListUser *DataUser)
{

    char choice;                                                        // Variabel untuk menyimpan pilihan user ('Y' atau 'N')
    printf("Apakah Anda ingin menyimpan data sebelum keluar? (Y/N): "); // Menanyakan apakah data ingin disimpan
    scanf(" %c", &choice);                                              // Membaca satu karakter dari input, spasi sebelum %c agar mengabaikan whitespace

    // Mengecek apakah user memilih untuk menyimpan data
    if (choice == 'Y' || choice == 'y') {
        savefile("src/file/datafile/user.csv", DataUser);
        printf("Data berhasil disimpan ke file.\n"); // Konfirmasi ke user
    }
    else {
        printf("Data tidak disimpan.\n"); // User memilih tidak menyimpan
    }

    printf("Keluar dari program...\n"); // Notifikasi keluar
}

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
            menu_help(id, *DataUser);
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
                register_pasien(DataUser);
            }
            else {
                printf("Kamu sudah login, silahkan logout terlebih dahulu\n");
            }
        }
        else if (compareInSensitive(command, commandTambahDokter) == 0) {
            if (status == 1) {
                tambah_dokter(DataUser);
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
