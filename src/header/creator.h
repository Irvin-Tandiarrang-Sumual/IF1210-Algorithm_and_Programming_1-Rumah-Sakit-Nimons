#ifndef CREATOR_H
#define CREATOR_H

#include "algorithm.h"
#include "display.h"
#include "file_handler.h"
#include "list_dinamik.h"
#include "map_dokter_queue.h"
#include "map_penyakit_handler.h"
#include "matrix_denah.h"
#include "pengobatan_handler.h"
#include "queue.h"
#include "string_handler.h"
#include "struct.h"
#include "validator.h"
#include "stack_perut.h"
char toLower(char c);
/* Fungsi untuk membuat suatu char menjadi lowercase */

void createUser(user* u);
/* membuat suatu user baru, di mana semua spesifikasinya dibuat default */

boolean expandUserBuffer(ListUser* dataUser);
/* Fungsi untuk melakukan pemindahan ListUser ke suatu List 
yang berukuran lebih besar TRUE -> Sukses, FALSE -> Gagal */

boolean expandObatBuffer(ListObat* dataObat);
/* Expand listobat jika sudah penuh, mengembalikan true jika berhasil
dan false jika gagal*/

boolean expandObatPenyakitBuffer(ListMapPenyakitObat* maps);
/* Expand list obat penyakit jika sudah penuh, mengembalikan true jika berhasil
dan false jika gagal*/

boolean expandPenyakitBuffer(ListPenyakit* dataPenyakit);
/* Expand list penyakit jika sudah penuh, mengembalikan true jika berhasil
dan false jika gagal*/

char* strTokenize(char* str, const char* pemisah);
/* strtok buatan sendiri */

String runLengthEncoding(String word);
/* Fungsi untuk melakukan run length encoding dan menghasilkan suatu kode unik*/

int randomIDGenerator(ListUser* DataUser);
/* Mengembalikan angka random 7 digit sebagai id*/

int cekRole(ListUser* DataUser, int indeks);
/* Mengembalikan role dalam bentuk angka,
0(bukan siapa-siapa), 1(manager), 2(dokter), 3(pasien)*/

String nomorKeKodeRuangan(Denah* rumahSakit, int nomor);
/* Mengubah nomor ruangan ke kode, misalnya dari 1 ke A1*/

void freeListUser(ListUser* DataUser);
/* Membebaskan list user secara keseluruhan agar tidak memmory leak*/

void setUserSehat(user* u, user current);
#endif