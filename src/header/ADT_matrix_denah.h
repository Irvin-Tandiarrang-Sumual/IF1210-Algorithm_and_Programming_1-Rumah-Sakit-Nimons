#ifndef ADT_MATRIX_DENAH_H
#define ADT_MATRIX_DENAH_H

#include "boolean.h"
#include "struct.h"

// ADTs
#include "ADT_linked_list_queue.h"
#include "ADT_list_dinamik.h"
#include "ADT_map_dokter_queue.h"
#include "ADT_map_penyakit_handler.h"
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

int** alokasiMatrixIdDokter(int row, int col);
/* Mengalokasikan matriks 2D integer berukuran row x col untuk menyimpan ID dokter */

void freeMatrixIdDokter(int** rumahSakit, int row);
/* Membebaskan memori matriks ID dokter yang telah dialokasikan */

void findRuanganDokter(int idDokter, Denah rumahSakit, int* row, int* col);
/* Mencari posisi (row, col) ruangan dokter berdasarkan ID dokter dalam denah rumah sakit */

void freeQueueDiRuangan(Denah rumahSakit, HashMapDokterQueue* maps);
/* Membebaskan antrean yang berada di seluruh ruangan rumah sakit */

#endif