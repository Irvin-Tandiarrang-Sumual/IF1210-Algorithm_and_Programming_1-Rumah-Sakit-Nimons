#ifndef STACK_PERUT_H
#define STACK_PERUT_H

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

void createStackPerut(stackPerut* s, int kapasitasAwal);
// Inisialisasi stack perut

void pushObat(stackPerut* s, int idObat);
// Push obat ke perut

boolean popObat(stackPerut* s, int* idObat);
// Pop obat dari perut, return -1 jika kosong

boolean stackPerutIsFull(stackPerut s);

boolean stackPerutIsEmpty(stackPerut s);

void printStackPerut(stackPerut* s) ;
// Lihat isi stack perut

void freeStackPerut(stackPerut* s) ;
// Dealokasi stack perut

boolean expandStackPerut(stackPerut* s);

int stackPerutLength(stackPerut s);
#endif