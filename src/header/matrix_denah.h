#ifndef MATRIX_DENAH_H
#define MATRIX_DENAH_H

#include "algorithm.h"
#include "creator.h"
#include "display.h"
#include "file_handler.h"
#include "list_dinamik.h"
#include "map_dokter_queue.h"
#include "map_penyakit_handler.h"
#include "pengobatan_handler.h"
#include "queue.h"
#include "string_handler.h"
#include "struct.h"
#include "validator.h"
#include "stack_perut.h"
int** alokasiMatrixIdDokter(int row, int col);

void freeMatrixIdDokter(int** rumahSakit, int row);

void findRuanganDokter(int idDokter, Denah rumahSakit,int* row, int* col);

#endif