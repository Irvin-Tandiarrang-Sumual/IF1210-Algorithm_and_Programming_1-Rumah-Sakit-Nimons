#include "struct.h"
#include "helpers.h"
void login (ListUser* DataUser, int* state, int* idPengakses)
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

    String usrname,  pword;
    setString(&usrname, usn);
    setString(&pword, pw);

    // Indeks login
    mergeSortString(DataUser, 0, DataUser->nEff - 1, TRUE, "username");
    int idx = binarySearchString(DataUser->buffer, 0, DataUser->nEff - 1, usrname, "username");

    // Cek username
    // Cek sudah terdaftar atau belum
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

void register_pasien(ListUser* DataUser){
    // Minta input username
    char usn[512];
    printf("Username: ");
    scanf("%511s", usn); // Buat prevent overflow

    // Minta input password
    char pw[512];
    printf("Password: ");
    scanf("%511s", pw); // Buat prevent overflow

    String usrname,  pword;
    setString(&usrname, usn);
    setString(&pword, pw);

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

    mergeSortString(DataUser, 0, DataUser->nEff - 1, TRUE, "username");
    // Cek sudah terdaftar atau belum
    if ((binarySearchString(DataUser->buffer, 0, DataUser->nEff - 1, usrname, "username")) != -1){
        // Sudah ada
        printf("Registrasi gagal! Pasien dengan usernama yang sama, %s ,sudah terdaftar.\n", usrname.data);
        return;
    }

    // Create pasiennya
    user pasien;
    createUser(&pasien);
    pasien.id = randomIDGenerator(DataUser);
    pasien.username = usrname;
    pasien.password = pword;

    // Tambahin ke data user
    DataUser->buffer[DataUser->nEff] = pasien;
    DataUser->nEff++;
    printf("Pasien %s berhasil ditambahkan!\n", pasien.username.data);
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
    // kalo salah kasih pesan peringatan

    // kalo bener
    // Minta input kode unik
    // minta input password
    // ganti password di database
}

void menu_help (int status)
{
    // status = 0 (false), = 1 (manager), = 2 (dokter), 3 (pasien)
    // cek udah login atau belum
        // belum, tampilin menu apa aja gitu yg tersedia
        // kalo manager, apa aja
        // kalo dokter, apa aja
        // kalo pasien, apa aja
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

void exit(ListUser* DataUser)
{
    // Nanya mau save atau ga
    // kalo ga, lgsg keluar aja
    // kalo
}
