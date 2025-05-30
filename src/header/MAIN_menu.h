#ifndef MAIN_MENU_H
#define MAIN_MENU_H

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
#include "MAIN_denah.h"
#include "MAIN_end.h"
#include "MAIN_minum.h"
#include "MAIN_pengobatan.h"
#include "MAIN_user.h"

// assist
#include "UTIL_display.h"
#include "UTIL_file_handler.h"
#include "UTIL_validator.h"

void menu_help(int status, char* name);
/* Fungsi untuk Menampilkan bantuan sesuai status user (0 = belum login, 1 = manager, 2 = dokter, 3 = pasien) dan nama user */

void master_menu(int status, ListPenyakit* DataPenyakit, ListUser* DataUser, Denah *rumahSakit, HashMapDokterQueue* hashMapDokQue, ListObat* DataObat, ListPengobatan* pengobatan, HashMapPenyakitObat* mapPO);
/* Menu utama program yang menerima input user, memproses perintah sesuai status login, dan mengakses fitur-fitur sesuai peran */

#endif