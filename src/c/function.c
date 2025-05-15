#include "function.h"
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

    *idPengakses = -1; // Default (gagal)
    *state = 0; // Default (gagal)
    if (idx == -1){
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
        return;
    }

    // Cek syntax penulisan password
    if (!(validatePasswordSyntax(pword))){
        printf("Registrasi gagal! Syntax password tidak valid.\n");
        return;
    }

    // Cari username
    int idx = userExists(DataUser, usrname);
    if (idx != -1){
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
    pengguna.id = randomIDGenerator(DataUser);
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
}

void logout (int* state, int* idPengakses)
{
    if (*state == 0){
        printf("Logout gagal!\n");
        printf("Anda belum login, silahkan login terlebih dahulu sebelum melakukan logout\n");
    } else {
        printf("Sampai jumpa!\n");
        *state = 0; // reset belum login
        *idPengakses = -1; // belum login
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
    if (idx == -1){
        printf("Username tidak terdaftar\n");
        return;
    }

    // Kalo username sudah terdaftar, test kode unik
    String kodeUnik = runLengthEncoding(usrname);
    printf("Kode Unik: ");
    char kodeInput[512];
    scanf("%511s", kodeInput);
    printf("\n");
    if (strcmp(kodeUnik.data, kodeInput) != 0){
        printf("Kode Unik Salah!\n");
        return;
    }

    // Minta input password
    String pword;
    printf("Password baru: ");
    getString(&pword);
    printf("\n");

    if (!(validatePasswordSyntax(pword))){
        printf("Penggantian password gagal! Syntax password tidak valid.\n");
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

void menu_help(int status, char* name){
    printf("=========== HELP ===========\n");
    if (status == 0 ){
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n");
        printf("    1. LOGIN: Masuk ke dalam akun yang sudah terdaftar\n");
        printf("    2. REGISTER: Membuat akun baru\n");
        printf("    3. EXIT: Keluar dari program\n");
    }else if( status >= 1 && status <= 3){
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

void tampilkanDenah(Denah* denah){
    printf("\n");
    // Print header kolom
    printf("    ");
    for (int i = 1; i <= denah->kolom; i++) {
        printf("%3d  ", i);
    }
    printf("\n");

    // Print garis pembatas atas
    printf("  +");
    for (int i = 0; i < denah->kolom; i++) {
        printf("-----+");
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
            } else {
                printf("     |");
            }
        }
        printf("\n");

        // Print garis pembatas bawah
        printf("  +");
        for (int j = 0; j < denah->kolom; j++) {
            printf("-----+");
        }
        printf("\n");
    }
}

void tampilkaRuangan(Denah* denah, ListUser* dataUser, char* ruanganInput){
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
    Ruangan* ruangan = &denah->ruangan[idx];

    printf("\n--- Detail Ruangan %s ---\n", ruanganInput);
    printf("Kapasitas : %d\n", denah->kapasitas);

    // Cari data dokter
    if (ruangan->dokterID != 0) {
        int idxDokter = binarySearchID(dataUser->buffer, 0, dataUser->nEff - 1, ruangan->dokterID);
        if (idxDokter != -1) {
            printf("Dokter : %s\n", dataUser->buffer[idxDokter].username.data);
        } else {
            printf("Dokter : (ID %d tidak ditemukan)\n", ruangan->dokterID);
        }
    } else {
        printf("Dokter : -\n");
    }

    // Tampilkan pasien
    printf("Pasien di dalam ruangan:\n");
    if (ruangan->jumlahPasien > 0) {
        for (int i = 0; i < ruangan->jumlahPasien; i++) {
            int idxPasien = binarySearchID(dataUser->buffer, 0, dataUser->nEff - 1, ruangan->pasienID[i]);
            if (idxPasien != -1) {
                printf("  %d. %s\n", i + 1, dataUser->buffer[idxPasien].username.data);
            } else {
                printf("  %d. (ID %d tidak ditemukan)\n", i + 1, ruangan->pasienID[i]);
            }
        }
    } else {
        printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
    }
    printf("---\n");
}

void lihat_user_berdasarkan_role(ListUser DataUser, char* role){
    // Minta kriteria menampilankanya
    // role : dokter, pasien, user (general)
    int choice, order;
    tampilkanPilihanSortir();
    scanf("%i", &choice);
    tampilkanUrutanSortir();
    scanf("%i", &order);

    if(choice == 1 && order == 1){ // Berdasarkan ID dan menaik
        mergeSortID(&DataUser, 0, &DataUser.nEff - 1, TRUE);
        printf("\nMenampilkan %s dengan ID terurut ascending...\n", role);
    } else if (choice == 1 && order == 2){ // Berdasarkan ID dan menurun
        mergeSortID(&DataUser, 0, &DataUser.nEff - 1, FALSE);
        printf("\nMenampilkan %s dengan ID terurut descending...\n", role);     
    } else if (choice == 2 && order == 1) {// Berdasrkan Nama dan menaik
        mergeSortString(&DataUser, 0, &DataUser.nEff - 1, TRUE, "username");
        printf("\nMenampilkan %s dengan Nama terurut ascending...\n", role);
    } else { // Berdasarkan nama dan menurun
         mergeSortString(&DataUser, 0, &DataUser.nEff - 1, FALSE, "username");
         printf("\nMenampilkan %s dengan Nama terurut descending...\n", role);
    }

    // Cek mo nampilin yg mana
    if (strcmp(role, "pasien") == 0){
        tampilkanPasien(DataUser);
    } else if (strcmp(role, "dokter") == 0){
        tampilkanDokter(DataUser);
    } else { // dah pasti general
        tampilkanUser(DataUser);
    }
}

void cari_user();

void lihat_antrean();

void assignDokter(Denah* rumahSakit, ListUser* DataUser){
    // Minta input username
    printf("Username: ");
    String usrname;
    getString(&usrname);

    // Minta input ruangan
    char ruang[16];
    printf("Ruangan: ");
    scanf("%15s", ruang);

    // Ubah ruangan ke ruangan
    char baris = ruang[0];
    int kolom = atoi(ruang + 1);

    // Cari id ruangan
    int idxRuangan = (baris - 'A') * rumahSakit->kolom + (kolom-1);

    // Cari id dokternya
    int idDokterInput = -1; // Dokter yang baru mau di-assign
    for (int i = 0; i < DataUser->nEff; i++){
        if (compareInSensitive(usrname, DataUser->buffer[i].username) == 0){
            idDokterInput = DataUser->buffer[i].id;
            break;
        }
    }

    if (idDokterInput == -1){
        printf("Tidak ada dokter yang bernama %s\n", usrname.data);
        return;
    }

    // Cek apakah dokternya sudah punya ruangan atau engga
    int ruanganTugas = -1;
    for (int i = 0; i < rumahSakit->baris * rumahSakit->kolom; i++){
        if (rumahSakit->ruangan[i].dokterID == idDokterInput){
            ruanganTugas = i;
            break;
        }
    }

    // convert ruangan tugas ke penulisan nama
    char kodeRuanganTugas[16];
    if (ruanganTugas != -1){
        int barisRT = ruanganTugas/ rumahSakit->kolom;
        int kolomRT = ruanganTugas % rumahSakit->kolom + 1;
        sprintf(kodeRuanganTugas, "%c%d", 'A' + barisRT, kolomRT);
    }

    int idDokterPendahulu =
        binarySearchID(DataUser->buffer, 0, DataUser->
        nEff - 1, rumahSakit->ruangan[idxRuangan].dokterID);

    // Kasus 1: Ruangan Kosong dan dokter belum di assign di ruang manapun
    if (rumahSakit->ruangan[idxRuangan].dokterID == -1 && ruanganTugas == -1)
    {
        rumahSakit->ruangan[idxRuangan].dokterID = idDokterInput;
        printf("Dokter %s berhasil diassign ke ruangan %s!\n", usrname.data, ruang);
    }
    // Kasus 2: Ruangan kosong tapi dokter sudah diassign di ruang lain
    else if (rumahSakit->ruangan[idxRuangan].dokterID == -1 && ruanganTugas != -1)
    {
        printf("Dokter %s sudah di-assign ke ruangan %s!\n", usrname.data, kodeRuanganTugas);
    }
    // Kasus 3: Ruangan tidak kosong dan dokter belum di-assign
    else if (rumahSakit->ruangan[idxRuangan].dokterID != -1 && ruanganTugas == -1){
        printf("Ruangan %s sudah ditempati oleh dokter %s!\n", ruang,
            DataUser->buffer[idDokterPendahulu].username.data);
        printf("Silakan cari ruangan lain untuk dokter %s.\n", usrname.data);
    }
    // Kasus 4: Ruangan tidak kosong dan dokter sudah diassign di ruang lain
    else // rumahSakit->ruangan[idxRuangan].dokterID != -1 && ruanganTugas != -1)
    {
        printf("Dokter %s sudah menempati ruangan %s!\n", usrname.data, ruang);
        printf("Ruangan %s juga sudah ditempati oleh dokter %s!\n",
            kodeRuanganTugas, DataUser->buffer[idDokterPendahulu].username.data);
    }
}

void diagnosis ();

void ngobatin ();

void aku_boleh_pulang_ga_dok();

void daftar_check_up();

void antrean_saya();

void minum_obat();

void minum_penawar();

void exitProgram(const char* fileUser, ListUser* DataUser){
    // Nanya mau save atau ga
    char choice;
    printf("Apakah Anda ingin menyimpan data sebelum keluar? (y/n): ");
    scanf(" %c", &choice);
    // kalo iya save dulu
    if (choice == 'Y' || choice == 'y'){
        saveFileUser(fileUser, DataUser);
        printf("Data berhasil disimpan.\n");
    } else {
        printf("Data tidak disimpan.\n");
    }
    // Free pointer yang dipakai
    freeListUser(DataUser);
    
    printf("Keluar dari program...\n");
}
