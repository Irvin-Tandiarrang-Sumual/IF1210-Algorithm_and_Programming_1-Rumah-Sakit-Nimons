#ifndef VALIDATOR_H
#define VALIDATOR_H

#include "algorithm.h"
#include "creator.h"
#include "display.h"
#include "file_handler.h"
#include "list_dinamik.h"
#include "map_dokter_queue.h"
#include "map_penyakit_handler.h"
#include "pengobatan_handler.h"
#include "matrix_denah.h"
#include "queue.h"
#include "string_handler.h"
#include "struct.h"
#include "stack_perut.h"
boolean validateUsernameSyntax(String username);
/* Fungsi untuk memvalidasi syntax username
username valid terdiri hanya dari huruf kecil dan huruf besar */

boolean validatePasswordSyntax(String password);
/* Fungsi untuk memvalidasi syntax username
username password terdiri hanya dari huruf kecil dan huruf besar */

int compareInSensitive(String a, String b);
/* Fungsi untuk melakukan perbandingan String yang case-insensitive*/

int userExists(ListUser* DataUser, String username);
/* cek apakah user dengan username tertentu sudah ada atau belum, kalau
sudah akan return index, kalau tidak akan return -1*/

int riwayatPenyakitExists(ListUser* DataUser, String penyakit);
/* cek apakah user dengan penyakit tertentu ada atau tidak, kalau ada akan return index,
kalau tidak akan return -1*/

int cariPenyakitDiDerita(user pasien, ListPenyakit listPenyakit);
/* mencari penyakit yang diderita user berdasarkan suhutubuh dll*/

float inputFloatPositif(const char* perintah);

int inputIntPositif(const char* perintah);

void inputDataMedis(user* pengguna);
#endif