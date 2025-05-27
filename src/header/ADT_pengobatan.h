#ifndef ADT_PENGOBATAN_H
#define ADT_PENGOBATAN_H

#include "boolean.h"
#include "struct.h"

// ADTs
#include "ADT_linked_list_queue.h"
#include "ADT_list_dinamik.h"
#include "ADT_map_dokter_queue.h"
#include "ADT_map_penyakit_handler.h"
#include "ADT_matrix_denah.h"
#include "ADT_obat.h"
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

void createListPengobatan(ListPengobatan* list, int capacity);

boolean expandInventory(inventory* penyimpanan);
/*Melakukan expand terhadap inventory obat jika sudah penuh*/

int hapusObatDiInventory(inventory* inventori, int pilihan);

boolean expandPengobatanBuffer(ListPengobatan* dataPengobatan);

void insertNewPemilikObat(ListPengobatan* dataPengobatan, int idPemilik);

boolean validateUrutanMinumObat(pengobatan milikPasien);

int cariIndeksPemilikPengobatan(ListPengobatan dataPengobatan, int idPemilik);

boolean kembalikanObatKeInventory(ListPengobatan* dataPengobatan, int indeksPemilik, int idObat);

void tampilkanDaftarObat(ListPengobatan *dataPengobatan, int indeksPemilik, ListObat *dataObat);

void mergePengobatanByID(ListPengobatan* dataPengobatan, int left, int mid, int right);
/* Fungsi untuk melakukan merge berdasarkan ID pemilik obat */

void mergeSortPengobatanByID(ListPengobatan* dataPengobatan, int left, int right);
/* Fungsi untuk melakukan merge sort berdasarkan ID pemilik obat */

int binarySearchPengobatanByID(pengobatan* dataPengobatan, int left, int right, int target);
/* Fungsi untuk melakukan binarysearch berdasarkan id pemilik, return -1 jika not found*/

void freeListPengobatan(ListPengobatan* dataPengobatan);
#endif