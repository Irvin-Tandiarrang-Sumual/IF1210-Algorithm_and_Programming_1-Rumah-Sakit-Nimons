#include "struct.h"
#include "helpers.h"
int login (ListUser DataUser)
{
    // return 0(false), 1(manager), 2(dokter), 3(pasien)
    // Minta input username
    // Minta input password

    // Cek username
    // Kalo gagal lgsg return 0
    // Kalo berhasil cek dulu password
        // kalo gagal lgsg return 0
        // kalo berhasil cek cek rolenya
            // return value sesuai role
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

void logout (int status)
{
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
