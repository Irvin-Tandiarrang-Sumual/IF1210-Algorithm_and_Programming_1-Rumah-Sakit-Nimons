#ifndef MATRIX_DENAH_H
#define MATRIX_DENAH_H

#include "algorithm.h"
#include "creator.h"
#include "display.h"
#include "file_handler.h"
#include "map_penyakit_handler.h"
#include "pengobatan_handler.h"
#include "queue.h"
#include "string_handler.h"
#include "struct.h"
#include "validator.h"

Ruangan** alokasiMatrixRuangan(int row, int col);

void freeMatrixRuangan(Ruangan** rumahSakit, int row);

void findRuanganDokter(int idDokter, Denah rumahSakit,int* row, int* col);

void masukkanPasienKeRuangan(Denah* rumahSakit, int rowRuangan, int colRuangan);
/*Memindahkan pasien dari queue ke ruangan*/

#endif