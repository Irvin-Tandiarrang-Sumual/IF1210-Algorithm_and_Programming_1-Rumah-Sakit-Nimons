#ifndef ADT_LIST_DINAMIK_H
#define ADT_LIST_DINAMIK_H

#include "boolean.h"
#include "struct.h"

// ADTs
#include "ADT_linked_list_queue.h"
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
#include "UTIL_file_handler.h"
#include "UTIL_validator.h"


void createListDinamik(ListDinamik* l, int capacity);
/* Membuat list dinamis baru dengan kapasitas awal sebesar capacity */

void dealokasiListDinamik(ListDinamik* l);
/* Menghapus list dinamis dan membebaskan memori yang digunakan */

boolean isEmptyListDinamik(ListDinamik l);
/* Mengecek apakah list dinamis kosong */

boolean isFullListDinamik(ListDinamik l);
/* Mengecek apakah list dinamis sudah penuh */

void insertListDinamik(ListDinamik* l, int val);
/* Menambahkan elemen val ke akhir list dinamis */

void deleteValListDinamik(ListDinamik* l, int val);
/* Menghapus elemen pertama yang bernilai val dari list dinamis (jika ada) */

int getElmtListDinamik(ListDinamik l, int idx);
/* Mengambil elemen list pada indeks idx */

void setElmtListDinamik(ListDinamik* l, int idx, int val);
/* Mengubah elemen list pada indeks idx menjadi val */

int lengthListDinamik(ListDinamik l);
/* Mengembalikan jumlah elemen dalam list dinamis */

boolean expandListDinamik(ListDinamik* l);
/* Menduplikasi kapasitas list dinamis jika penuh, mengembalikan true jika berhasil */

int deleteElmtListDinamik(ListDinamik* l, int idx);
/* Menghapus elemen pada indeks idx dan mengembalikannya */

void copyListDinamik(ListDinamik lIn, ListDinamik* lOut);
/* Menyalin isi list dinamis lIn ke lOut */

#endif 