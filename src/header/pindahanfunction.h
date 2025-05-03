#ifndef FUNCTION_H
#define FUNCTION_H

#include "struct.h"
#include <stdio.h>

int login (manager manager, ListDokter dokter, ListPasien pasien);

void register_pasien(ListPasien* pasien);

void logout(int status);

void lupa_password(manager* manager, ListDokter* dokter, ListPasien* pasien);

void menu_help(int status, char *name );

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


void masterMenu(int status, user DataUser);

void exitprogram(manager manager, ListDokter *dokter, ListPasien *pasien);

#endif
