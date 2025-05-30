#ifndef MAIN_AUTH_H
#define MAIN_AUTH_H

#include "boolean.h"
#include "struct.h"

// ADTs
#include "ADT_linked_list_queue.h"
#include "ADT_list_dinamik.h"
#include "ADT_map_dokter_queue.h"
#include "ADT_map_penyakit_handler.h"
#include "ADT_matrix_denah.h"
#include "ADT_obat.h"
#include "ADT_pengobatan.h"
#include "ADT_penyakit.h"
#include "ADT_stack_perut.h"
#include "ADT_string.h"
#include "ADT_user.h"
#include "ADT_user_algorithm.h"

// fitur utama
#include "MAIN_antrean.h"
#include "MAIN_auth.h"
#include "MAIN_end.h"
#include "MAIN_menu.h"
#include "MAIN_minum.h"
#include "MAIN_pengobatan.h"
#include "MAIN_user.h"

// assist
#include "UTIL_display.h"
#include "UTIL_file_handler.h"
#include "UTIL_validator.h"

void login(ListUser* DataUser, int* state, int* idPengakses);
/* Fungsi Untuk Melakukan proses login user dengan input username dan password.
   Mengubah state dan idPengakses jika login berhasil */

void registrasi(ListUser* DataUser, boolean pasien);
/* Fungsi Untuk Melakukan registrasi user baru (pasien atau dokter) dengan validasi syntax username dan password */

void logout(int* state, int* idPengakses);
/* Fungsi Untuk Melakukan proses logout user jika sebelumnya sudah login */

void lupa_password(ListUser* DataUser);
/* Fungsi Untuk Mengganti password user dengan verifikasi kode unik berbasis username dan validasi password baru */

#endif