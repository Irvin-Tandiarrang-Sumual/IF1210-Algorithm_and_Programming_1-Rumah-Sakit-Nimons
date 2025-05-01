#include "struct.h"
#include "helpers.h"
int login (manager manager, pasien arr_dokter[], pasien arr_pasien[])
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

void register_pasien(pasien arr_pasien[])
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

void lupa_password(manager* manager, pasien arr_pasien[], dokter arr_dokter[])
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

void exit(manager manager, dokter arr_dokter[], pasien arr_pasien[])
{
    // Nanya mau save atau ga
    // kalo ga, lgsg keluar aja
    // kalo
}
