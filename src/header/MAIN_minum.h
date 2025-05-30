#ifndef MAIN_MINUM_H
#define MAIN_MINUM_H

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
#include "MAIN_menu.h"
#include "MAIN_pengobatan.h"
#include "MAIN_user.h"

// assist
#include "UTIL_display.h"
#include "UTIL_file_handler.h"
#include "UTIL_validator.h"

void minum_obat(ListPengobatan* dataPengobatan, int idPasien, ListObat* dataObat);
/* Fungsi untuk memilih dan meminum obat dari inventory pasien */

void minum_penawar(ListPengobatan* dataPengobatan, int idPemilik, ListObat* dataObat);
/* Fungsi untuk mengeluarkan obat yang sudah diminum (penawar) dan mengembalikannya ke inventory */

#endif