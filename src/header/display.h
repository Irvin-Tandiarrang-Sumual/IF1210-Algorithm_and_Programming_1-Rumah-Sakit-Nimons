#ifndef DISPLAY_H
#define DISPLAY_H

#include "algorithm.h"
#include "creator.h"
#include "file_handler.h"
#include "matrix_denah.h"
#include "map_dokter_queue.h"
#include "map_penyakit_handler.h"
#include "pengobatan_handler.h"
#include "queue.h"
#include "string_handler.h"
#include "struct.h"
#include "validator.h"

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

void tampilkanAntrean(queuePasien antrianPasien, ListUser dataUser);
/* Menampilan isi antrean di suatu ruangan*/

void PilihTampilkanDokterAvaible(ListUser DataUser, Denah RumahSakit, HashMapDokterQueue map, int *IdDokterPilihan);
/* Menampilkan dan memberikan pilihan kepada dokter yang bisa diakses */

#endif