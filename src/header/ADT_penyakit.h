#ifndef ADT_PENYAKIT_H
#define ADT_PENYAKIT_H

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

void mergePenyakitByID(ListPenyakit* dataPenyakit, int left, int mid, int right);

void mergeSortPenyakitByID(ListPenyakit* dataPenyakit, int left, int right);

int binarySearchPenyakitByID(ListPenyakit* dataPenyakit, int left, int right, int target);

void mergeStringPenyakit(ListPenyakit* dataPenyakit, int left, int mid, int right);

void mergeSortStringPenyakit(ListPenyakit* dataPenyakit, int left, int right);

int binarySearchStringPenyakit(penyakit* data, int left, int right, String target);

boolean expandPenyakitBuffer(ListPenyakit* dataPenyakit);
/* Expand list penyakit jika sudah penuh, mengembalikan true jika berhasil
dan false jika gagal*/

void freeListPenyakit(ListPenyakit* DataPenyakit);

void createPenyakit(penyakit* p);

#endif