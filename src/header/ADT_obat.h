#ifndef ADT_OBAT_H
#define ADT_OBAT_H

#include "boolean.h"
#include "struct.h"

// ADTs
#include "ADT_linked_list_queue.h"
#include "ADT_list_dinamik.h"
#include "ADT_map_dokter_queue.h"
#include "ADT_map_penyakit_handler.h"
#include "ADT_matrix_denah.h"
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

void mergeObatByID(ListObat* dataObat, int left, int mid, int right);
/* Melakukan merge dua subarray berdasarkan ID obat secara menaik */

void mergeSortObatByID(ListObat* dataObat, int left, int right);
/* Mengurutkan list obat berdasarkan ID obat menggunakan algoritma merge sort */

int binarySearchObatByID(ListObat* dataObat, int left, int right, int target);
/* Mencari indeks obat dengan ID tertentu menggunakan binary search
   Mengembalikan indeks jika ditemukan, -1 jika tidak */

boolean expandObatBuffer(ListObat* dataObat);
/* Menambahkan kapasitas penyimpanan list obat jika penuh
   Mengembalikan true jika berhasil, false jika gagal */

void freeListObat(ListObat* DataObat);
/* Membebaskan seluruh memori yang digunakan oleh list obat */

void createObat(obat* o);
/* Menginisialisasi data awal dari sebuah entitas obat */

#endif
