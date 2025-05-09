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

void menu_help(int status, char* name);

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

void master_menu(int status, ListUser* DataUser);

void exitProgram(const char* fileUser, ListUser* DataUser);
#endif
