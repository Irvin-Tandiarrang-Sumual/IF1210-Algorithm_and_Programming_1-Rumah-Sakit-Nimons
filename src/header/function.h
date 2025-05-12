#ifndef FUNCTION_H
#define FUNCTION_H

#include "algorithm.h"
#include "creator.h"
#include "file_handler.h"
#include "struct.h"
#include "validator.h"
#include <stdio.h>
#include "boolean.h"


void login (ListUser* DataUser, int* state, int* idPengakses);

void register_pasien(ListUser* DataUser);

void logout (int* state, int* idPengakses);

void lupa_password(ListUser* DataUser);

void menu_help(int id, ListUser DataUser);

void tampilkanDenah(Denah* denah);
/* Fungsi untuk mencetak denah ke layar*/

void tampilkanRuangan(Denah* denah, ListUser* dataUser, char* ruanganInput);
/* Fungsi untuk menampilkan isi ruangan yang dipilih ke layar*/

void lihat_user(ListUser *DataUser, int pil);

void cari_user(ListUser *DataUser, int pil);

void lihat_antrean();

void tambah_dokter(ListUser *DataUser);

void diagnosis ();

void ngobatin ();

void aku_boleh_pulang_ga_dok();

void daftar_check_up();

void antrean_saya();

void minum_obat();

void minum_penawar();

void master_menu(int status, ListUser* DataUser, Denah* rumahSakit);

void exitProgram(ListUser* DataUser);
#endif
