#ifndef MAIN_PENGOBATAN_H
#define MAIN_PENGOBATAN_H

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
#include "MAIN_minum.h"
#include "MAIN_user.h"

// assist
#include "UTIL_display.h"
#include "UTIL_file_handler.h"
#include "UTIL_validator.h"

void diagnosis(int idDokter, ListUser* dataUser, ListPenyakit dataPenyakit, 
    HashMapDokterQueue* mapDokQue, ListPengobatan* dataPengobatan);
/* Fungsi untuk mendiagnosis pasien di antrean dokter dan memperbarui data pengobatan */

void ngobatin(int idDokter, ListUser dataUser, HashMapPenyakitObat mapPenyakitObat, 
    ListObat dataObat, ListPengobatan* dataPengobatan, HashMapDokterQueue* map, ListPenyakit dataPenyakit);
/* Fungsi untuk memberikan obat kepada pasien sesuai diagnosis di antrean dokter */

void aku_boleh_pulang_ga_dok(Denah rumahSakit,ListUser* dataUser, int idPasien, ListPengobatan* dataPengobatan, 
    HashMapDokterQueue* mapDokQue, HashMapPenyakitObat* mapPO, ListObat dataObat);
/* Fungsi untuk memeriksa apakah pasien boleh pulang dan mengupdate status serta antrean */

#endif