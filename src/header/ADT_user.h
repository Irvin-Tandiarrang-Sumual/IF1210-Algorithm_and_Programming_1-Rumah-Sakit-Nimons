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
/* Membuat entitas user baru dengan atribut default */

boolean expandUserBuffer(ListUser* dataUser);
/* Menambahkan kapasitas list user jika sudah penuh
   Mengembalikan true jika berhasil, false jika gagal */

void setUserSehat(user* u);
/* Menyetel kondisi user menjadi sehat */

int nextIDGenerator(ListUser* DataUser);
/* Mengembalikan ID berikutnya berdasarkan ID maksimum yang sudah ada */

int cekRole(ListUser* DataUser, int indeks);
/* Mengembalikan role user berdasarkan indeks
   0 = bukan siapa-siapa, 1 = manager, 2 = dokter, 3 = pasien */

void freeListUser(ListUser* DataUser);
/* Membebaskan seluruh memori yang digunakan oleh list user */

void inputDataMedis(user* pengguna);
/* Meminta input data medis untuk user tertentu */

int userExists(ListUser* DataUser, String username);
/* Mengecek apakah username sudah ada di list user
   Mengembalikan indeks jika ada, -1 jika tidak */

int riwayatPenyakitExists(ListUser* DataUser, String penyakit);
/* Mengecek apakah penyakit tertentu pernah diderita user manapun
   Mengembalikan indeks user jika ditemukan, -1 jika tidak */

int cariPenyakitDiDerita(user pasien, ListPenyakit listPenyakit);
/* Menentukan penyakit yang diderita user berdasarkan suhu tubuh dan gejala lainnya */

#endif