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
/* Menginisialisasi list pengobatan dengan kapasitas tertentu */

boolean expandPengobatanBuffer(ListPengobatan* dataPengobatan);
/* Menambahkan kapasitas penyimpanan pada list pengobatan jika penuh
   Mengembalikan true jika berhasil, false jika gagal */

void insertNewPemilikObat(ListPengobatan* dataPengobatan, int idPemilik);
/* Menambahkan pemilik obat baru ke dalam list pengobatan */

boolean validateUrutanMinumObat(pengobatan milikPasien, HashMapPenyakitObat* mapPO, ListObat dataObat);
/* Memvalidasi urutan minum obat pasien berdasarkan penyakit dan urutan obat yang benar */

int cariIndeksPemilikPengobatan(ListPengobatan dataPengobatan, int idPemilik);
/* Mengembalikan indeks pemilik pengobatan dalam list berdasarkan ID pemilik */

void tampilkanDaftarObat(ListPengobatan *dataPengobatan, int indeksPemilik, ListObat *dataObat);
/* Menampilkan daftar obat milik pasien berdasarkan indeks pemilik */

void freeListPengobatan(ListPengobatan* dataPengobatan);
/* Membebaskan seluruh memori yang digunakan oleh list pengobatan */

void deletePemilikObat(ListPengobatan* dataPengobatan, int idPemilik);
/* Menghapus data pemilik obat dari list pengobatan berdasarkan ID */

void fillIDPenyakit(ListPenyakit dataPenyakit, ListUser dataUser, ListPengobatan* dataPengobatan);
/* Mengisi ID penyakit ke data pengobatan untuk user yang sudah masuk setelah load file */

#endif