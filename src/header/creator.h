#ifndef CREATOR_H
#define CREATOR_H

#include "algorithm.h"
#include "display.h"
#include "file_handler.h"
#include "string_handler.h"
#include "struct.h"
#include "display.h"
#include "validator.h"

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

boolean expandObatPenyakitBuffer(ListObatPenyakit* dataObatPenyakit);
/* Expand list obat penyakit jika sudah penuh, mengembalikan true jika berhasil
dan false jika gagal*/

boolean expandPenyakitBuffer(ListPenyakit* dataPenyakit);
/* Expand list penyakit jika sudah penuh, mengembalikan true jika berhasil
dan false jika gagal*/

void createString(String* str);
/* Fungsi deklarasi suatu String dengan str.data = NULL & str.length = 0 */

void setString(String* str, const char* token);
/* Fungsi untuk membuat suatu String sesuai dengan token */

char* strTokenize(char* str, const char* pemisah);
/* strtok buatan sendiri */

String runLengthEncoding(String word);
/* Fungsi untuk melakukan run length encoding dan menghasilkan suatu kode unik*/

int randomIDGenerator(ListUser* DataUser);
/* Mengembalikan angka random 7 digit sebagai id*/

int cekRole(ListUser* DataUser, int indeks);
/* Mengembalikan role dalam bentuk angka,
0(bukan siapa-siapa), 1(manager), 2(dokter), 3(pasien)*/

void freeString(String* str);

// Fungsi untuk mengkonversi kode ruangan ke ID numerik
int kodeRuanganKeId(Denah* rumahSakit, const char* kode);

// Fungsi untuk mengkonversi ID numerik ke kode ruangan
String idKeKodeRuangan(Denah* rumahSakit, int id);

#endif