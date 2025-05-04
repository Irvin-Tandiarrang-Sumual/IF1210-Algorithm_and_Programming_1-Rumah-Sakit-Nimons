#ifndef FUNCTION_H
#define FUNCTION_H

#include "struct.h"

int login (ListUser DataUser, int *state, char *username);

user* get_user_data(ListUser DataUser, const char *username);

void register_pasien(ListUser* DataUser);

void logout(int *state, char *username);

void lupa_password(ListUser* DataUser);

void menu_help(int status, const char *username, ListUser DataUser );

void master_menu(int status, ListUser *DataUser);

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

void exitprogram(ListUser* DataUser);
#endif
