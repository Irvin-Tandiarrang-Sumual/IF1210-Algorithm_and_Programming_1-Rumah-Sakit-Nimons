#ifndef FUNCTION_H
#define FUNCTION_H

#include "algorithm.h"
#include "creator.h"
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

void login(ListUser* DataUser, int* state, int* idPengakses);

void registrasi(ListUser* DataUser, boolean pasien);

void logout (int* state, int* idPengakses);

void lupa_password(ListUser* DataUser);

void menu_help(int status, char* name);

void tampilkanDenah(Denah* denah);
/* Fungsi untuk mencetak denah ke layar*/

void tampilkanRuangan(Denah* denah, ListUser* dataUser, char* ruanganInput, HashMapDokterQueue map, boolean printLuar);
/* Fungsi untuk menampilkan isi ruangan yang dipilih ke layar*/

void lihat_user_berdasarkan_role(ListUser DataUser, char* role);
/* Fungsi untuk melihat data user berdasarkan role tertentu maupun general*/

void cari_user(ListUser DataUser, char* role);

void lihat_antrean(Denah rumahSakit, ListUser dataUser, HashMapDokterQueue map);

void assignDokter(Denah* rumahSakit, ListUser* DataUser, HashMapDokterQueue* mapDokQue);

void diagnosis(int idDokter, ListUser* dataUser, ListPenyakit dataPenyakit, HashMapDokterQueue* mapDokQue, ListPengobatan* dataPengobatan);

void ngobatin(int idDokter, ListUser dataUser, ListMapPenyakitObat mapPenyakitObat, ListObat dataObat, ListPengobatan* dataPengobatan, HashMapDokterQueue* map, ListPenyakit dataPenyakit);

void aku_boleh_pulang_ga_dok(Denah rumahSakit,ListUser* dataUser, int idPasien, ListPengobatan dataPengobatan, HashMapDokterQueue* mapDokQue);

void daftar_check_up(int idPasien, ListUser* dataUser, Denah rumahSakit, HashMapDokterQueue* mapDokQue);

void antrean_saya(int idPasien, Denah rumahSakit, HashMapDokterQueue map, ListUser dataUser);

void minum_obat(ListPengobatan* dataPengobatan, int idPasien, ListObat* dataObat);

void minum_penawar(ListPengobatan* dataPengobatan, int idPemilik, ListObat* dataObat);

void exitProgram(const char* fileUser, ListUser* DataUser);

void master_menu(int status, ListPenyakit* DataPenyakit, ListUser* DataUser, Denah *rumahSakit, HashMapDokterQueue* hashMapDokQue, ListObat* DataObat, ListPengobatan* pengobatan);
#endif
