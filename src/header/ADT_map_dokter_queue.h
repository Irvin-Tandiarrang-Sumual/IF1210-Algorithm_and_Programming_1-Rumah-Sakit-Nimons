#ifndef ADT_MAP_DOKTER_QUEUE_H
#define ADT_MAP_DOKTER_QUEUE_H

#include "boolean.h"
#include "struct.h"

// ADTs
#include "ADT_linked_list_queue.h"
#include "ADT_list_dinamik.h"
#include "ADT_map_penyakit_handler.h"
#include "ADT_matrix_denah.h"
#include "ADT_obat.h"
#include "ADT_pengobatan.h"
#include "ADT_penyakit.h"
#include "ADT_stack_perut.h"
#include "ADT_string.h"
#include "ADT_user.h"
#include "ADT_user_algorithm.h"

// fitur utama
#include "MAIN_antrean.h"
#include "MAIN_auth.h"
#include "MAIN_denah.h"
#include "MAIN_end.h"
#include "MAIN_menu.h"
#include "MAIN_minum.h"
#include "MAIN_pengobatan.h"
#include "MAIN_user.h"

// assist
#include "UTIL_display.h"
#include "UTIL_file_handler.h"
#include "UTIL_validator.h"

int hashDokterKeQueue(int kapasitas, int idDokter);

boolean insertHashMapDokterKeQueue(HashMapDokterQueue* map, int idDokter, queuePasien antrean);

boolean insertHashMapDokterKeQueueDalamRuangan(HashMapDokterQueue* map, int idDokter, ListDinamik dalamRuangan);

queuePasien* getHashMapDokterKeQueue(HashMapDokterQueue* map, int idDokter);

ListDinamik* getHashMapDokterKeQueueDalamRuangan(HashMapDokterQueue* map, int idDokter);

void createHashMapDokterKeQueue(HashMapDokterQueue* map, int kapasitas);

void freeHashMapDokterKeQueue(HashMapDokterQueue* map);

void keluarinPasienDariRuangan(Denah rumahSakit, HashMapDokterQueue* mapDokQue, int idPasien);

#endif