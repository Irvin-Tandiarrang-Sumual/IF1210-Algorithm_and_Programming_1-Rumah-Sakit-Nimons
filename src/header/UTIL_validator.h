#ifndef UTIL_VALIDATOR_H
#define UTIL_VALIDATOR_H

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

boolean validateUsernameSyntax(String username);
/* Fungsi untuk memvalidasi syntax username
username valid terdiri hanya dari huruf kecil dan huruf besar */

boolean validatePasswordSyntax(String password);
/* Fungsi untuk memvalidasi syntax password
password valid terdiri hanya dari huruf kecil dan huruf besar */

float inputFloatPositif(const char* perintah, float BatasInputMin, float BatasInputMax, char *satuan);
/* Meminta input float positif dari pengguna dalam rentang tertentu */

int inputIntPositif(const char* perintah, int BatasInputMin, int BatasInputMax, char *satuan);
/* Meminta input integer positif dari pengguna dalam rentang tertentu */

#endif