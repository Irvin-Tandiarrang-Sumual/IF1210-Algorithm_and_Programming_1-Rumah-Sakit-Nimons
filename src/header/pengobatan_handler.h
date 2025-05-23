#ifndef PENGOBATAN_HANDLER_H
#define PENGOBATAN_HANDLER_H

#include "algorithm.h"
#include "creator.h"
#include "display.h"
#include "file_handler.h"
#include "map_dokter_queue.h"
#include "matrix_denah.h"
#include "queue.h"
#include "string_handler.h"
#include "struct.h"
#include "validator.h"
#include "stack_perut.h"
boolean expandInventory(inventory* penyimpanan);
/*Melakukan expand terhadap inventory obat jika sudah penuh*/

boolean expandPengobatanBuffer(ListPengobatan* dataPengobatan);

void insertNewPemilikObat(ListPengobatan* dataPengobatan, int idPemilik);

boolean validateUrutanMinumObat(pengobatan milikPasien);

int cariIndeksPemilikPengobatan(ListPengobatan dataPengobatan, int idPemilik);
#endif