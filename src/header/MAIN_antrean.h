#ifndef MAIN_ANTREAN_H
#define MAIN_ANTREAN_H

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
#include "MAIN_auth.h"
#include "MAIN_denah.h"
#include "MAIN_end.h"
#include "MAIN_menu.h"
#include "MAIN_minum.h"
#include "MAIN_pengobatan.h"
#include "MAIN_user.h"

// assist
#include "UTIL_display.h"
#include "UTIL_file_handler.h"
#include "UTIL_validator.h"

void lihat_antrean(Denah rumahSakit, ListUser dataUser, HashMapDokterQueue map);
/* Fungsi Untuk Menampilkan denah rumah sakit beserta daftar ruangan yang memiliki dokter dan antreannya */

void daftar_check_up(int idPasien, ListUser* dataUser, Denah rumahSakit, HashMapDokterQueue* mapDokQue);
/* Fungsi Untuk Melakukan pendaftaran pasien ke antrean check-up dokter yang tersedia */

void antrean_saya(int idPasien, Denah rumahSakit, HashMapDokterQueue map, ListUser dataUser);
/* Fungsi Untuk Menampilkan status antrean check-up pasien berdasarkan id pasien */

#endif