#ifndef ADT_STRING_H
#define ADT_STRING_H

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

char toLower(char c);
/* Fungsi untuk membuat suatu char menjadi lowercase */

void freeString(String* str);
/* Membebaskan String agar tidak mengakibatkan memmory leak*/

void createString(String* str);
/* Fungsi deklarasi suatu String dengan str.data = NULL & str.length = 0 */

void getString(String* str);
/* Meminta input dalam bentuk string*/

void setString(String* str, const char* token);
/* Fungsi untuk membuat suatu String sesuai dengan token */

void stripNewLine(char* s);
/* Menghapus karakter newline ('\n') dari string */

char* strTokenize(char* str, const char* pemisah);
/* strtok buatan sendiri */

String runLengthEncoding(String word);
/* Fungsi untuk melakukan run length encoding dan menghasilkan suatu kode unik*/

String nomorKeKodeRuangan(Denah* rumahSakit, int nomor);
/* Mengubah nomor ruangan ke kode, misalnya dari 1 ke A1*/

int compareInSensitive(String a, String b);
/* Fungsi untuk melakukan perbandingan String yang case-insensitive*/

#endif