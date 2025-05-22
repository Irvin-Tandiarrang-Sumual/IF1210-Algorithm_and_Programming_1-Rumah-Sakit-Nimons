#include "header/function.h"
#include <stdio.h>
#include <stdlib.h>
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
    // freeString(&usrname);
    // freeString(&pword);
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

void tampilkanDenah(Denah* denah){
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
            printf(" %c%d |", 'A' + i, j + 1);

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

void tampilkanRuangan(Denah* denah, ListUser* dataUser, char* ruanganInput, HashMapDokterQueue map, boolean printLuar){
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
    int barisIdx = baris - 'A';
    int kolomIdx = kolom - 1;
    int idRuanganDokterDiTampilkan = denah->dokterID[barisIdx][kolomIdx];

    printf("\n--- Detail Ruangan %s ---\n", ruanganInput);
    printf("Kapasitas : %d\n", denah->kapasitasDalam + denah->kapasitasLuar);

    // Cari data dokter
    if (idRuanganDokterDiTampilkan != 0) {
        int idxDokter = binarySearchID(dataUser->buffer, 0, dataUser->nEff - 1, idRuanganDokterDiTampilkan);
        if (idxDokter != UNEXISTS) {
            printf("Dokter : %s\n", dataUser->buffer[idxDokter].username.data);
        } else {
            printf("Dokter : -\n");
            printf(">> Pasien di antrean:\n");
            printf("   Tidak ada pasien dalam ruangan saat ini.\n");
            printf("----------------------------------");
            return;
        }
    } else {
        printf("Dokter : -\n");
        printf(">> Pasien di antrean:\n");
        printf("   Tidak ada pasien dalam ruangan saat ini.\n");
        printf("----------------------------------");
        return;
    }

    // Tampilkan pasien
    // cari di map
    queuePasien* pasien = getHashMapDokterKeQueue(&map, idRuanganDokterDiTampilkan);
    printQueue(*pasien, dataUser, printLuar);
}

void lihat_user_berdasarkan_role(ListUser DataUser, char* role){
    // Minta kriteria menampilankanya
    // role : dokter, pasien, user (general)
    int choice, order;
    tampilkanPilihanSortir();
    scanf("%i", &choice);
    tampilkanUrutanSortir();
    scanf("%i", &order);

    sortBasedOn(&DataUser, choice, order, role);

    // Cek mo nampilin yg mana
    if (strcmp(role, "pasien") == 0){
        tampilkanPasien(DataUser, "lihat", UNEXISTS, NULL);
    } else if (strcmp(role, "dokter") == 0){
        tampilkanDokter(DataUser, "lihat", UNEXISTS);
    } else { // dah pasti general
        tampilkanUser(DataUser, "lihat", UNEXISTS); // Anggap aja indeksnya sembarang
    }
}

void cari_user(ListUser DataUser, char* role){
    // Tentukan based on apa dulu
    tampilkanPilihanCariUser(role);
    int choice;
    scanf("%i", &choice);

    if (choice == 1){ // Berdasarkan ID
        int id;
        printf("\n>>> Masukkan nomor ID %s: ", role);
        scanf("%i", &id);
        // Bisa langsung binarysearch karena DataUser input sudah terurut based on ID secara menaik
        int idx = binarySearchID(DataUser.buffer, 0, DataUser.nEff - 1, id); 
        if (idx != UNEXISTS && strcmp(DataUser.buffer[idx].role.data, "manager") != 0){ // Selain manager
            printf("\nMenampilkan %s dengan nomor ID %d...\n",role, id);
            if (strcmp(role, "user") == 0){
                tampilkanUser(DataUser, "cari", idx);
            } else if (strcmp(role, "dokter") == 0) {
                tampilkanDokter(DataUser, "cari", idx);
            } else { // pasien
                tampilkanPasien(DataUser, "cari", idx, NULL);
            }
            return;
        } else {
            printf("\nTidak ditemukan %s dengan nomor ID %d!\n",role, id);
            return;
        }
    } else if (choice == 2) { // Berdasarkan username
        String nama;
        printf("\n>>> Masukkan nama %s: ", role);
        getString(&nama);
        int idx = userExists(&DataUser, nama);
        if (idx != UNEXISTS && strcmp(DataUser.buffer[idx].role.data, "manager") != 0) { // Selain manager
            printf("\nMenampilkan %s dengan nama %s...\n", role, nama.data);
            if (strcmp(role, "user") == 0){
                tampilkanUser(DataUser, "cari", idx);
            } else if (strcmp(role, "dokter") == 0) {
                tampilkanDokter(DataUser, "cari", idx);
            } else { // pasien
                tampilkanPasien(DataUser, "cari", idx,NULL);
            }
            freeString(&nama);
            return;
        } else {
            printf("\nTidak ditemukan %s dengan nama %s!\n", role, nama.data);
            freeString(&nama);
            return;
        }
    } else { // choice == 3 (khusus untuk pasien)
        // Minta input
        String penyakit;
        printf("\n>>> Masukkan nama penyakit: ");
        getString(&penyakit);
        tampilkanPilihanSortir();
        int sortChoice;
        scanf("%i", &sortChoice);
        tampilkanUrutanSortir();
        int order;
        scanf("%i", &order);

        // Cek dulu ada atau engga
        int idx = riwayatPenyakitExists(&DataUser, penyakit);
        if (idx == UNEXISTS){
            printf("\nTidak ditemukan %s dengan riwayat penyakit %s!\n", role, penyakit.data);
            freeString(&penyakit);
            return;
        }

        // Melakukan sortir tergantung pilihan dan urutan
        sortBasedOn(&DataUser, sortChoice, order, role);
        tampilkanPasien(DataUser, "cari_penyakit", UNEXISTS, penyakit.data);
        freeString(&penyakit);
    }
}

void lihat_antrean(Denah rumahSakit, ListUser dataUser, HashMapDokterQueue map){
    // Kasih lihat denah secara keseluruhan dulu
    tampilkanDenah(&rumahSakit);

    // tampilkan ruangan yang tidak kosong
    for (int i = 0; i < rumahSakit.baris; i++){
        for (int j = 0; j < rumahSakit.kolom; j++){
            if (rumahSakit.dokterID[i][j] != UNEXISTS){
                char kode[16];
                snprintf(kode, sizeof(kode), "%c%d", 'A' + i, j+ 1);
                tampilkanRuangan(&rumahSakit, &dataUser, kode, map, TRUE);
            }
        }
    }
}

void assignDokter(Denah* rumahSakit, ListUser* DataUser, HashMapDokterQueue* mapDokQue){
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
    int barisIdx = baris - 'A';
    int kolomIdx = kolom - 1;

    if (barisIdx < 0 || barisIdx >= rumahSakit->baris || kolomIdx < 0 || kolomIdx >= rumahSakit->kolom) {
        printf("Ruangan %s tidak valid!\n", ruang);
        return;
    }

    // Cari id dokternya
    int idDokterInput = UNEXISTS; // Dokter yang baru mau di-assign
    for (int i = 0; i < DataUser->nEff; i++){
        if (compareInSensitive(usrname, DataUser->buffer[i].username) == 0){
            idDokterInput = DataUser->buffer[i].id;
            break;
        }
    }

    if (idDokterInput == UNEXISTS){
        printf("Tidak ada dokter yang bernama %s\n", usrname.data);
        return;
    }

    // Cek apakah dokternya sudah punya ruangan atau engga
    int ruanganTugasBaris = UNEXISTS;
    int ruanganTugasKolom = UNEXISTS;
    boolean found = FALSE;
    for (int i = 0; i < rumahSakit->baris; i++){
        for (int j = 0; j < rumahSakit->kolom; j++){
            if (rumahSakit->dokterID[i][j] == idDokterInput){
                ruanganTugasBaris = i;
                ruanganTugasKolom = j;
                found = TRUE;
                break;
            }
        }
        if (found == TRUE){
            break;
        }
    }

    // convert ruangan tugas ke penulisan nama
    char kodeRuanganTugas[16];
    if (ruanganTugasBaris != UNEXISTS && ruanganTugasKolom != UNEXISTS){
        sprintf(kodeRuanganTugas, "%c%d", 'A' + ruanganTugasBaris, ruanganTugasKolom + 1);
    }

    int idDokterPendahulu =
        binarySearchID(DataUser->buffer, 0, DataUser->
        nEff - 1, rumahSakit->dokterID[barisIdx][kolomIdx]);

    // Kasus 1: Ruangan Kosong dan dokter belum di assign di ruang manapun
    if (rumahSakit->dokterID[barisIdx][kolomIdx] == UNEXISTS && ruanganTugasBaris == UNEXISTS && ruanganTugasKolom == UNEXISTS)
    {
        // masukkan dokternya ke hashMap
        queuePasien antrean;
        createQueue(&antrean);
        if (!(insertHashMapDokterKeQueue(mapDokQue, idDokterInput, antrean))){
            printf("Gagal alokasi dokter");
            return;
        }
        rumahSakit->dokterID[barisIdx][kolomIdx] = idDokterInput;
        printf("Dokter %s berhasil diassign ke ruangan %s!\n", usrname.data, ruang);
    }
    // Kasus 2: Ruangan kosong tapi dokter sudah diassign di ruang lain
    else if (rumahSakit->dokterID[barisIdx][kolomIdx] == UNEXISTS && ruanganTugasBaris != UNEXISTS && ruanganTugasKolom != UNEXISTS)
    {
        printf("Dokter %s sudah di-assign ke ruangan %s!\n", usrname.data, kodeRuanganTugas);
    }
    // Kasus 3: Ruangan tidak kosong dan dokter belum di-assign
    else if (rumahSakit->dokterID[barisIdx][kolomIdx] != UNEXISTS && ruanganTugasBaris == UNEXISTS && ruanganTugasKolom == UNEXISTS){
        printf("Ruangan %s sudah ditempati oleh dokter %s!\n", ruang,
            DataUser->buffer[idDokterPendahulu].username.data);
        printf("Silakan cari ruangan lain untuk dokter %s.\n", usrname.data);
    }
    // Kasus 4: Ruangan tidak kosong dan dokter sudah diassign di ruang lain
    else // rumahSakit->ruangan[idxRuangan].dokterID != UNEXISTS && ruanganTugasBaris != UNEXISTS && ruanganTugasKolom != UNEXISTS)
    {
        printf("Dokter %s sudah menempati ruangan %s!\n", usrname.data, kodeRuanganTugas);
        printf("Ruangan %s juga sudah ditempati oleh dokter %s!\n",
            ruang, DataUser->buffer[idDokterPendahulu].username.data);
    }
}

// void diagnosis(int idPengakses, ListUser* dataUser, ListPenyakit dataPenyakit, Denah rumahSakit){

//     /* Diasumsikan yg masuk ni udh pasti cm dokter aja*/
//     // Cari dulu dia di ruangan mana
//     int row;
//     int col;
//     findRuanganDokter(idPengakses, rumahSakit, &row, &col);

//     if (row == -1 && col == -1 ){
//         printf("Dokter belum di-assign ke ruangan manapun\n");
//         return;
//     }

//     // udh punya ruangan, cek dulu kosong atau engga yg ada di ruangan sm queuenya
//     if (rumahSakit.ruangan[row][col].jumlahPasien == 0 
//         && queue_length(rumahSakit.ruangan[row][col].antreanPasien) == 0){
//         printf("Tidak ada pasien untuk diperiksa\n");
//     }

//     // Siapin status kalo dia sehat
//     String sehat;
//     setString(&sehat, "sehat");

//     // Cek skrg pasiennya sakit apa sj
//     while (rumahSakit.ruangan[row][col].jumlahPasien != 0) // loop selama ga kosong
//     {
//         /* code */
//     }
// }

void ngobatin();

void aku_boleh_pulang_ga_dok();

void daftar_check_up();

void antrean_saya();

void minum_obat(ListPengobatan* list, int id_pasien, ListObat* dataObat) {
    // Validasi pointer list pengobatan
    if (list == NULL || list->buffer == NULL) {
        printf("[ERROR] ListPengobatan atau buffer-nya NULL\n");
        return;
    }

    // Cari indeks pengobatan pasien menggunakan binary search (pastikan list sudah disortir)
    int idxPengobatan = binarySearchPengobatanByID(list->buffer, 0, list->jumlahPemilikObat - 1, id_pasien);
    if (idxPengobatan == UNEXISTS) {
        printf("Pasien tidak memiliki data pengobatan!\n");
        return;
    }

    // Referensi ke data pengobatan pasien
    pengobatan* p = &list->buffer[idxPengobatan];

    // Validasi inventory
    if (p->obatDimiliki.idObat == NULL) {
        printf("[ERROR] Inventory belum dialokasikan!\n");
        return;
    }

    if (p->obatDimiliki.jumlahObat == 0) {
        printf("Tidak ada obat di inventory.\n");
        return;
    }

    // Validasi alokasi stack perut
    if (p->obatDiminum.idObat == NULL) {
        printf("[INFO] Stack perut belum dialokasikan. Mengalokasi sekarang...\n");
        createStackPerut(&p->obatDiminum);
        if (p->obatDiminum.idObat == NULL) {
            printf("[ERROR] Alokasi stack perut gagal!\n");
            return;
        }
    }

    // Tampilkan daftar obat di inventory
    printf("============ DAFTAR OBAT ============\n");
    for (int i = 0; i < p->obatDimiliki.jumlahObat; i++) {
        int idObat = p->obatDimiliki.idObat[i];
        int idx = binarySearchObatByID(dataObat, 0, dataObat->nEff - 1, idObat);

        if (idx != UNEXISTS) {
            printf("%d. %s\n", i + 1, dataObat->buffer[idx].nama_obat.data);
        } else {
            printf("%d. Obat ID=%d (nama tidak ditemukan)\n", i + 1, idObat);
        }
    }

    // Input pilihan obat dari user
    printf("\n>>> Pilih obat untuk diminum: ");
    int pilihan;
    if (scanf("%d", &pilihan) != 1) {
        printf("\nInput tidak valid! Harus berupa angka.\n");
        while (getchar() != '\n'); // flush input buffer
        return;
    }

    if (pilihan < 1 || pilihan > p->obatDimiliki.jumlahObat) {
        printf("\nPilihan nomor tidak tersedia!\n");
        return;
    }

    // Ambil ID obat yang dipilih dan hapus dari inventory
    int idObat = hapusInventory(&p->obatDimiliki, pilihan);
    if (idObat == -1) {
        printf("[ERROR] Gagal mengambil obat dari inventory.\n");
        return;
    }

    // Masukkan obat ke stack perut
    pushObat(&p->obatDiminum, idObat);

    // Cari nama obat untuk konfirmasi
    int idxNama = binarySearchObatByID(dataObat, 0, dataObat->nEff - 1, idObat);
    if (idxNama != UNEXISTS) {
        stripNewLine(dataObat->buffer[idxNama].nama_obat.data);
        printf("GLEKGLEKGLEK... %s berhasil diminum!!!\n", dataObat->buffer[idxNama].nama_obat.data);
    } else {
        printf("GLEKGLEKGLEK... Obat ID=%d berhasil diminum!!!\n", idObat);
    }
}

void minum_penawar(ListPengobatan* list, int id_pasien, ListObat* dataObat) {
    // Validasi pointer list
    if (list == NULL || list->buffer == NULL) {
        printf("[ERROR] List pengobatan tidak valid!\n");
        return;
    }

    // Cari indeks pasien
    int idx = binarySearchPengobatanByID(list->buffer, 0, list->jumlahPemilikObat - 1, id_pasien);
    if (idx == UNEXISTS) {
        printf("Perut kosong!! Belum ada obat yang dimakan.\n");
        return;
    }

    pengobatan* p = &list->buffer[idx];

    // Cek apakah stack perut kosong
    if (p->obatDiminum.top == 0) {
        printf("Perut kosong!! Belum ada obat yang dimakan.\n");
        return;
    }

    // Ambil ID obat dari stack
    int topIdx = p->obatDiminum.top - 1;
    int idObat = p->obatDiminum.idObat[topIdx];

    // Kurangi stack (pop manual)
    p->obatDiminum.top--;

    // Tambahkan kembali ke inventory
    if (p->obatDimiliki.jumlahObat >= p->obatDimiliki.kapasitas) {
        if (!expandInventory(&p->obatDimiliki)) {
            printf("[ERROR] Gagal expand inventory saat menambahkan kembali obat.\n");
            return;
        }
    }
    p->obatDimiliki.idObat[p->obatDimiliki.jumlahObat++] = idObat;

    // Cari nama obat
    int idxObat = binarySearchObatByID(dataObat, 0, dataObat->nEff - 1, idObat);
    if (idxObat != UNEXISTS) {
        stripNewLine(dataObat->buffer[idxObat].nama_obat.data);
        printf("Uwekkk!!! %s keluar dan kembali ke inventory\n", dataObat->buffer[idxObat].nama_obat.data);
    } else {
        printf("Uwekkk!!! Obat ID=%d keluar dan kembali ke inventory\n", idObat);
    }
}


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

void master_menu(int status, ListUser *DataUser, Denah *rumahSakit, HashMapDokterQueue* hashMapDokQue, ListObat* DataObat, ListPengobatan* pengobatan)
{
    char input[MAX_INPUT_MASTER_MENU];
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
    String commandMinumObat;
    createString(&commandMinumObat);
    setString(&commandMinumObat, "minum_obat");
    String commandMinumPenawar;
    createString(&commandMinumPenawar);
    setString(&commandMinumPenawar, "minum_penawar");
    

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
            mergeSortID(DataUser, 0, DataUser->nEff - 1, TRUE);
            int idx = binarySearchID(DataUser->buffer, 0, DataUser->nEff - 1, id);
            menu_help(status, DataUser->buffer[idx].username.data);
        }
        else if (compareInSensitive(command, commandExit) == 0) {
            exitProgram("src/file/datafile/user.csv", DataUser);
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
                tampilkanRuangan(rumahSakit, DataUser, command2.data, *hashMapDokQue, FALSE);
            }
        }
        else if (compareInSensitive(command, commandRegister) == 0 || compareInSensitive(command, commandTambahDokter) == 0) {
            if (status == 0 && compareInSensitive(command, commandRegister) == 0) {
                registrasi(DataUser, TRUE);
            }
            else if (compareInSensitive(command, commandTambahDokter) == 0){
                if (status == 1){
                    registrasi(DataUser, FALSE);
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
        else if (compareInSensitive(command, commandAssignDokter) == 0) {
            if (status == 1) {
                assignDokter(rumahSakit, DataUser, hashMapDokQue);
            }
            else {
                printf("Kamu bukan manager, tidak dapat mengakses fitur ASSIGN_DOKTER\n");
            }
        }
        else if (compareInSensitive(command, commandMinumObat) == 0) {
            if (status == 3) { // hanya pasien
                minum_obat(pengobatan, id, DataObat);
            } else {
                printf("Hanya pasien yang dapat menggunakan fitur MINUM_OBAT\n");
            }
        }
        else if (compareInSensitive(command, commandMinumPenawar) == 0) {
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
}
