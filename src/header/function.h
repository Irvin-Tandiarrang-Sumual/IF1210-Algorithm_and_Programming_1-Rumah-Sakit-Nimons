#ifndef FUNCTION_H
#define FUNCTION_H

#include "struct.h"

int login(manager manager, pasien arr_dokter[], pasien arr_pasien[]);

void register_pasien(pasien arr_pasien[]);

void logout(int status);

void lupa_password(manager* manager, pasien arr_pasien[], dokter arr_dokter[]);

void menu_help(int status);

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

void exit(manager manager, dokter arr_dokter[], pasien arr_pasien[]);
#endif
