#ifndef FUNCTION_H
#define FUNCTION_H

#include "algorithm.h"
#include "creator.h"
#include "display.h"
#include "file_handler.h"
#include "string_handler.h"
#include "struct.h"
#include "validator.h"


void login(ListUser* DataUser, int* state, int* idPengakses);

// void register_pasien(ListUser* DataUser);

void registrasi(ListUser* DataUser, boolean pasien);

void logout (int* state, int* idPengakses);

void lupa_password(ListUser* DataUser);

void menu_help(int status, char* name);

// void denah_rumah_sakit(Denah* denah, ListUser* dataUser);

void tampilkanDenah(Denah* denah);
/* Fungsi untuk mencetak denah ke layar*/

void tampilkanRuangan(Denah* denah, ListUser* dataUser, char* ruanganInput);
/* Fungsi untuk menampilkan isi ruangan yang dipilih ke layar*/

void lihat_user_berdasarkan_role(ListUser DataUser, char* role);
/* Fungsi untuk melihat data user berdasarkan role tertentu maupun general*/

void cari_user();

void lihat_antrean();

// void tambah_dokter();
void assignDokter(Denah* rumahSakit, ListUser* DataUser);

void diagnosis ();

void ngobatin ();

void aku_boleh_pulang_ga_dok();

void daftar_check_up();

void antrean_saya();

void minum_obat();

void minum_penawar();

void exitProgram(const char* fileUser, ListUser* DataUser);
#endif
