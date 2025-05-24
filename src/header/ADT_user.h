#ifndef ADT_USER_H
#define ADT_USER_H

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

void createUser(user* u);
/* membuat suatu user baru, di mana semua spesifikasinya dibuat default */

boolean expandUserBuffer(ListUser* dataUser);
/* Fungsi untuk melakukan pemindahan ListUser ke suatu List 
yang berukuran lebih besar TRUE -> Sukses, FALSE -> Gagal */

void setUserSehat(user* u, user current);

int randomIDGenerator(ListUser* DataUser);
/* Mengembalikan angka random 7 digit sebagai id*/

int cekRole(ListUser* DataUser, int indeks);
/* Mengembalikan role dalam bentuk angka,
0(bukan siapa-siapa), 1(manager), 2(dokter), 3(pasien)*/

void freeListUser(ListUser* DataUser);
/* Membebaskan list user secara keseluruhan agar tidak memmory leak*/

void inputDataMedis(user* pengguna);

int userExists(ListUser* DataUser, String username);
/* cek apakah user dengan username tertentu sudah ada atau belum, kalau
sudah akan return index, kalau tidak akan return -1*/

int riwayatPenyakitExists(ListUser* DataUser, String penyakit);
/* cek apakah user dengan penyakit tertentu ada atau tidak, kalau ada akan return index,
kalau tidak akan return -1*/

int cariPenyakitDiDerita(user pasien, ListPenyakit listPenyakit);
/* mencari penyakit yang diderita user berdasarkan suhutubuh dll*/
#endif