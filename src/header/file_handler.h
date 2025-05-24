#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "algorithm.h"
#include "creator.h"
#include "display.h"
#include "list_dinamik.h"
#include "pengobatan_handler.h"
#include "queue.h"
#include "map_dokter_queue.h"
#include "map_penyakit_handler.h"
#include "matrix_denah.h"
#include "string_handler.h"
#include "struct.h"
#include "validator.h"
#include "stack_perut.h"
boolean loadDataUser(const char* filename, ListUser* dataUser);
/* Fungsi untuk melakukan load data user dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */

boolean loadPenyakit(const char* filename, ListPenyakit* dataPenyakit);
/* Fungsi untuk melakukan load data penyakit dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */

boolean loadObat(const char* filename, ListObat* dataObat);
/* Fungsi untuk melakukan load data obat dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */

boolean loadObatPenyakit(const char* filename, ListMapPenyakitObat* maps);
/* Fungsi untuk melakukan load data obat penyakit dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */

boolean loadFileConfig(const char* filename, Denah* rumahSakit, ListPengobatan* pengobatan, HashMapDokterQueue* map);
/* Fungsi untuk melakukan load data config ke masing-masing adt terkait
TRUE -> Sukses, FALSE -> Gagal */

void saveFileUser(const char* filename, ListUser *DataUser);
/* Melakukan penyimpanan data user terbaru ke csv file*/
#endif