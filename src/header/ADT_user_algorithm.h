#ifndef ADT_USER_ALGORITHM_H
#define ADT_USER_ALGORITHM_H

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
#include "ADT_stack_perut.h"
#include "ADT_string.h"
#include "ADT_user.h"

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

void mergeID(ListUser* DataUser, int left, int mid, int right, boolean ascending);
/* Fungsi untuk melakukan merge berdasarkan ID */

void mergeSortID(ListUser* DataUser, int left, int right, boolean ascending);
/* Fungsi untuk melakukan merge sort berdasarkan ID */

void mergeString(ListUser* DataUser, int left, int mid, int right, boolean ascending, char* field);
/* Fungsi untuk melakukan merge berdasarkan string berdasarkan username, role, maupun riwayat penyakit */

void mergeSortString(ListUser* DataUser, int left, int right, boolean ascending, char* field);
/* Fungsi untuk melakukan merge berdasarkan string berdasarkan username, role, maupun riwayat penyakit */

int binarySearchID(user* DataUser, int left, int right, int target);
/* Melakukan binarysearch berdasarkan id, return -1 jika not found*/

int binarySearchString(user* DataUser, int left, int right, String target, char* field);
/* Melakukan binarysearch berdasarkan username riwayat penyakit, return -1 jika not found*/

int sortBasedOn(ListUser* DataUser,int choice, int order, char* role);
/* Melakukan sort berdasarkan pilihan dan urutan tertentu*/

#endif