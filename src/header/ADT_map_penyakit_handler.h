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

int hashPenyakit(int kapasitas, int penyakitID);

void createHashMapPenyakitObat(HashMapPenyakitObat* map, int kapasitas);

boolean insertHashMapPenyakitObat(HashMapPenyakitObat* map, int penyakitID, ListDinamik obatList);

ListDinamik* getHashMapPenyakitObat(HashMapPenyakitObat* map, int penyakitID);

void freeHashMapPenyakitObat(HashMapPenyakitObat* map);

void expandHashMapPenyakitObat(HashMapPenyakitObat* map);

boolean addObatToPenyakitDenganUrutan(HashMapPenyakitObat* map, int penyakitID, int obatID, int order);

void printHashMapPenyakitObat(HashMapPenyakitObat* maps);
#endif