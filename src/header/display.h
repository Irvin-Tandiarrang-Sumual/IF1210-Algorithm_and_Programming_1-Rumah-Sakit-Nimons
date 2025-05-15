#ifndef DISPLAY_H
#define DISPLAY_H

#include "algorithm.h"
#include "creator.h"
#include "file_handler.h"
#include "string_handler.h"
#include "struct.h"
#include "validator.h"

void tampilkanPilihanSortir();
/* Menampilkan pilihan sortir pada saat hendak melihat user/pasien/dokter */

void tampilkanUrutanSortir();
/* Menampilkan urutan sortir pada saat hendak melihat user/pasien/dokter */

void tampilkanUser(ListUser DataUser);
/* Menampilkan user yang ada kecuali manager*/

void tampilkanDokter(ListUser DataUser);
/* Menampilkan dokter saja*/

void tampilkanPasien(ListUser DataUser);
/* Menampilkan pasien saja*/
#endif
