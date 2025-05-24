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
// Inisialisasi stack perut

void pushObat(stackPerut* s, int idObat);
// Push obat ke perut

boolean popObat(stackPerut* s, int* idObat);
// Pop obat dari perut, return -1 jika kosong

boolean stackPerutIsFull(stackPerut s);

boolean stackPerutIsEmpty(stackPerut s);

void printStackPerut(stackPerut* s) ;
// Lihat isi stack perut

void freeStackPerut(stackPerut* s) ;
// Dealokasi stack perut

boolean expandStackPerut(stackPerut* s);

int stackPerutLength(stackPerut s);
#endif