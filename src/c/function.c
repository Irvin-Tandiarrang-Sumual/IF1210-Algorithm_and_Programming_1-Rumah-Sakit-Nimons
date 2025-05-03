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

void register_pasien(ListUser* DataUser)
{
    String username, password;
    // Minta input username
    printf("Masukkan username: ");
    scanf("%s", username.data);
    // Minta input password
    printf("Masukkan password: ");
    scanf("%s", password.data);
    printf("\n");
    // Cek ada/ga di arr_pasien && cek syntax keduanya
    int found = 0;
    ListUser dataUser;
    loadDataUser("user.csv", &dataUser);
    char *cari = username.data;
    for (int i = 0; i < dataUser.nEff; i++) {
        if (strcmp(dataUser.buffer[i].username.data, cari) == 0) {
            found = 1;
            break;
        }
    }
    if (found){
        printf("Registrasi gagal! Pasien dengan nama %s sudah terdaftar.\n", username.data);
    }
    else {
        if (validasi_syntax_username(username) && validasi_syntax_password(password)){
            // Create pasiennya
            user pas;
            createUser(&pas);
            // Tambahin ke arr_pasien[]
            char line[256];
            sprintf(line, "0,%s,%s,pasien,0,0,0,0,0,0,0,0,0,0,0,0", username.data, password.data);
            load_user(line, &pas);
            
            printf("Pasien %s berhasil ditambahkan!\n", username.data);
        }
    }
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
