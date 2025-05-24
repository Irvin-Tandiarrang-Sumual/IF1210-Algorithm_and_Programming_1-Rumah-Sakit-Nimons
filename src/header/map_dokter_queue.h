#ifndef MAP_DOKTER_QUEUE_H
#define MAP_DOKTER_QUEUE_H

#include "algorithm.h"
#include "creator.h"
#include "display.h"
#include "file_handler.h"
#include "list_dinamik.h"
#include "queue.h"
#include "string_handler.h"
#include "struct.h"
#include "validator.h"
#include "map_penyakit_handler.h"
#include "matrix_denah.h"
#include "stack_perut.h"
int hashDokterKeQueue(int kapasitas, int idDokter);

boolean insertHashMapDokterKeQueue(HashMapDokterQueue* map, int idDokter, queuePasien antrean);

boolean insertHashMapDokterKeQueueDalamRuangan(HashMapDokterQueue* map, int idDokter, ListDinamik dalamRuangan);

queuePasien* getHashMapDokterKeQueue(HashMapDokterQueue* map, int idDokter);

ListDinamik* getHashMapDokterKeQueueDalamRuangan(HashMapDokterQueue* map, int idDokter);

void createHashMapDokterKeQueue(HashMapDokterQueue* map, int kapasitas);

void freeHashMapDokterKeQueue(HashMapDokterQueue* map);

void keluarinPasienDariRuangan(Denah rumahSakit, HashMapDokterQueue* mapDokQue, int idPasien);

#endif