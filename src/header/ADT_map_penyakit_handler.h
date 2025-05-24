#ifndef ADT_MAP_PENYAKIT_HANDLER_H
#define ADT_MAP_PENYAKIT_HANDLER_H

#include "boolean.h"
#include "struct.h"

// ADTs
#include "ADT_linked_list_queue.h"
#include "ADT_list_dinamik.h"
#include "ADT_map_dokter_queue.h"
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
#include "UTIL_file_handler.h"
#include "UTIL_validator.h"

void insertObatID(PenyakitObatMap* map, int idObat, int urutanMinum);

void mergeMapPenyakitByID(ListMapPenyakitObat* dataMapPenyakit, int left, int mid, int right);
/* Fungsi untuk melakukan merge berdasarkan ID penyakit */

void mergeSortMapPenyakitByID(ListMapPenyakitObat* dataMapPenyakit, int left, int right);
/* Fungsi untuk melakukan merge sort berdasarkan ID penyakit*/

int binarySearchPenyakitID(ListMapPenyakitObat* maps, int left, int right, int target);
/* Fungsi untuk mencari map penyakit dengan id tertentu di list maps*/

boolean expandObatPenyakitBuffer(ListMapPenyakitObat* maps);
/* Expand list obat penyakit jika sudah penuh, mengembalikan true jika berhasil
dan false jika gagal*/
#endif