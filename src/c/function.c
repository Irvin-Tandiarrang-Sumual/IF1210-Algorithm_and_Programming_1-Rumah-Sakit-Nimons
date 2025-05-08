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
    // Minta input username
    // Minta input password
    // Cek ada/ga di arr_pasien && cek syntax keduanya
    // Create pasiennya
    // Tambahin ke arr_pasien[]
}

void logout (int status)
{
    // status = 0 (false), = 1 (manager), = 2 (dokter), 3 (pasien)
    // Kalo ga 0, ga bs logout
}

void lupa_password(ListUser* DataUser)
{
    // Meminta username dari user
    printf("Username: ");
    String username;
    readString(&username);

    // Inisialisasi pencarian user dengan username tersebut
    boolean found = false;
    int i = 0;

    // Mencari username pada list user
    while (i < DataUser->nEff && !found) {
        if (isStringEqual(DataUser->buffer[i].username, username)) {
            found = true; // Username ditemukan
        } else {
            i++; // Lanjut ke user berikutnya
        }
    }

    // Jika tidak ditemukan, tampilkan pesan error dan keluar dari fungsi
    if (!found) {
        printf("Username tidak terdaftar!\n");
        return;
    }

    // Jika ditemukan, lanjut minta kode unik dari user
    printf("Kode Unik: ");
    String kode_input;
    readString(&kode_input);

    // Generate kode unik asli menggunakan Run-Length Encoding dari username
    String kode_asli = runLengthEncoding(username);

    // Cek apakah kode yang dimasukkan user sesuai
    if (!isStringEqual(kode_input, kode_asli)) {
        printf("Kode unik salah!\n");
        return;
    }

    // Jika kode unik benar, lanjutkan ke input password baru
    printf("Halo %s %s, silakan daftarkan ulang password anda!\n",
           DataUser->buffer[i].role.data, username.data);
    printf("Password Baru: ");
    String new_password;
    readString(&new_password);

    // Ganti password user di database
    setString(&DataUser->buffer[i].password, new_password.data);
    printf("\nPassword berhasil diubah!\n");

    // Dealokasi string dinamis yang digunakan
    freeString(&username);
    freeString(&kode_input);
    freeString(&kode_asli);
    freeString(&new_password);
    // Meminta username dari user
    printf("Username: ");
    String username;
    readString(&username);

    // Inisialisasi pencarian user dengan username tersebut
    boolean found = false;
    int i = 0;

    // Mencari username pada list user
    while (i < DataUser->nEff && !found) {
        if (isStringEqual(DataUser->buffer[i].username, username)) {
            found = true; // Username ditemukan
        } else {
            i++; // Lanjut ke user berikutnya
        }
    }

    // Jika tidak ditemukan, tampilkan pesan error dan keluar dari fungsi
    if (!found) {
        printf("Username tidak terdaftar!\n");
        return;
    }

    // Jika ditemukan, lanjut minta kode unik dari user
    printf("Kode Unik: ");
    String kode_input;
    readString(&kode_input);

    // Generate kode unik asli menggunakan Run-Length Encoding dari username
    String kode_asli = runLengthEncoding(username);

    // Cek apakah kode yang dimasukkan user sesuai
    if (!isStringEqual(kode_input, kode_asli)) {
        printf("Kode unik salah!\n");
        return;
    }

    // Jika kode unik benar, lanjutkan ke input password baru
    printf("Halo %s %s, silakan daftarkan ulang password anda!\n",
           DataUser->buffer[i].role.data, username.data);
    printf("Password Baru: ");
    String new_password;
    readString(&new_password);

    // Ganti password user di database
    setString(&DataUser->buffer[i].password, new_password.data);
    printf("\nPassword berhasil diubah!\n");

    // Dealokasi string dinamis yang digunakan
    freeString(&username);
    freeString(&kode_input);
    freeString(&kode_asli);
    freeString(&new_password);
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

void exitprogram(ListUser* DataUser)
void exitprogram(ListUser* DataUser)
{
    char choice;
    printf("Apakah Anda ingin menyimpan data sebelum keluar? (Y/N): ");
    scanf(" %c", &choice);

    if (choice == 'Y' || choice == 'y') {
        save_user_data(DataUser); // Panggil fungsi helper untuk menyimpan user
    } else {
        printf("Data tidak disimpan.\n");
    }

    printf("Keluar dari program...\n");
    exitprogram(0);
}