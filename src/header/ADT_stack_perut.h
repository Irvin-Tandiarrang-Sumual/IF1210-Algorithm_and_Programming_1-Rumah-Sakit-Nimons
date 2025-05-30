#ifndef ADT_STACK_PERUT_H
#define ADT_STACK_PERUT_H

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

void createStackPerut(stackPerut* s, int kapasitasAwal);
/* Inisialisasi stack perut dengan kapasitas awal tertentu */

void pushObat(stackPerut* s, int idObat);
/* Menambahkan ID obat ke dalam stack perut */

int popObat(stackPerut* s);
/* Mengeluarkan ID obat dari stack perut
   Mengembalikan -1 jika stack kosong */

boolean stackPerutIsFull(stackPerut s);
/* Mengecek apakah stack perut sudah penuh */

boolean stackPerutIsEmpty(stackPerut s);
/* Mengecek apakah stack perut kosong */

void printStackPerut(stackPerut* s);
/* Menampilkan isi stack perut ke layar */

void freeStackPerut(stackPerut* s);
/* Dealokasi stack perut untuk mencegah memory leak */

boolean expandStackPerut(stackPerut* s);
/* Menambahkan kapasitas stack perut jika penuh
   Mengembalikan true jika berhasil, false jika gagal */

int stackPerutLength(stackPerut s);
/* Mengembalikan jumlah elemen yang ada dalam stack perut */

#endif