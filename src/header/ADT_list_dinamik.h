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

void dealokasiListDinamik(ListDinamik* l);

boolean isEmptyListDinamik(ListDinamik l);

boolean isFullListDinamik(ListDinamik l);

void insertListDinamik(ListDinamik* l, int val);

void deleteValListDinamik(ListDinamik* l, int val);

int getElmtListDinamik(ListDinamik l, int idx);

void setElmtListDinamik(ListDinamik* l, int idx, int val);

int lengthListDinamik(ListDinamik l);

boolean expandListDinamik(ListDinamik* l);

int deleteElmtListDinamik(ListDinamik* l, int idx);

void copyListDinamik(ListDinamik lIn, ListDinamik* lOut);

#endif 