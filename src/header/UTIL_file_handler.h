#ifndef UTIL_FILE_HANDLER_H
#define UTIL_FILE_HANDLER_H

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
#include "MAIN_pengobatan.h"
#include "MAIN_user.h"

// assist
#include "UTIL_display.h"
#include "UTIL_validator.h"

boolean loadDataUser(const char* filename, ListUser* dataUser);
/* Fungsi untuk melakukan load data user dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */

boolean loadPenyakit(const char* filename, ListPenyakit* dataPenyakit);
/* Fungsi untuk melakukan load data penyakit dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */

boolean loadObat(const char* filename, ListObat* dataObat);
/* Fungsi untuk melakukan load data obat dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */

boolean loadObatPenyakit(const char* filename, HashMapPenyakitObat* maps);
/* Fungsi untuk melakukan load data obat penyakit dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */

boolean loadFileConfig(const char* filename, Denah* rumahSakit, ListPengobatan* pengobatan, HashMapDokterQueue* map);
/* Fungsi untuk melakukan load data config ke masing-masing adt terkait
TRUE -> Sukses, FALSE -> Gagal */

void saveFileUser(const char* filename, ListUser *DataUser);
/* Melakukan penyimpanan data user terbaru ke csv file*/

void saveFileConfig(const char* filename, Denah rumahSakit, HashMapDokterQueue mapDokQue, ListPengobatan dataPengobatan);
/* Menyimpan data denah, antrean dokter, dan data pengobatan terbaru ke file konfigurasi dalam format CSV */
#endif