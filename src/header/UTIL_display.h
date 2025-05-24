#ifndef UTIL_DISPLAY_H
#define UTIL_DISPLAY_H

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
#include "UTIL_file_handler.h"
#include "UTIL_validator.h"
void tampilkanHelpBelumLogin();
/* Menampilkan pesan untuk membantu yang belum login pada menu & help*/

void tampilkanHelpManager(char* name);
/* Menampilkan pesan untuk membantu manager pada menu & help*/

void tampilkanHelpDokter(char* name);
/* Menampilkan pesan untuk membantu dokter pada menu & help*/

void tampilkanHelpPasien(char* name);
/* Menampilkan pesan untuk membantu pasien pada menu & help*/

void tampilkanFootnote();
/* Menampilkan footnote pada menu & help*/

void tampilkanPilihanSortir();
/* Menampilkan pilihan sortir pada saat hendak melihat user/pasien/dokter */

void tampilkanUrutanSortir();
/* Menampilkan urutan sortir pada saat hendak melihat user/pasien/dokter */

void tampilkanUser(ListUser DataUser, char* tugas, int indeks);
/* Menampilkan user yang ada kecuali manager*/

void tampilkanDokter(ListUser DataUser, char* tugas, int indeks);
/* Menampilkan dokter saja*/

void tampilkanPasien(ListUser DataUser, char* tugas, int indeks, char* penyakit);
/* Menampilkan pasien saja*/

void tampilkanPilihanCariUser(char* role);
/* Menampilkan pilihan saat mau mencari user berdasarkan role*/

void tampilkanPasienDalamRuangan(ListDinamik pasien, ListUser dataUser);


#endif