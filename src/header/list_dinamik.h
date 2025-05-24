#ifndef LISTDINAMIK_H
#define LISTDINAMIK_H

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

void createListDinamik(ListDinamik* l, int capacity);

void dealokasiListDinamik(ListDinamik* l);

boolean isEmptyListDinamik(ListDinamik l);

boolean isFullListDinamik(ListDinamik l);

void insertListDinamik(ListDinamik* l, int val);

void deleteListDinamik(ListDinamik* l, int val);

int getElmtListDinamik(ListDinamik l, int idx);

void setElmtListDinamik(ListDinamik* l, int idx, int val);

// Mendapatkan jumlah elemen efektif
int lengthListDinamik(ListDinamik l);
#endif 