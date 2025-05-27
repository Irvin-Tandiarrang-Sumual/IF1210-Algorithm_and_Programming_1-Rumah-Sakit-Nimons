#ifndef ADT_LINKED_LIST_QUEUE_H
#define ADT_LINKED_LIST_QUEUE_H

#include "boolean.h"
#include "struct.h"

// ADTs
#include "ADT_list_dinamik.h"
#include "ADT_map_dokter_queue.h"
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

queueAddress newNodePasien(int id);

void createQueue(queuePasien *q);

void enqueue(queuePasien *q, int id);
/*Melakukan enqueue*/

void dequeue(queuePasien *q, int *id);
/*Melakukan dequeue*/

boolean queue_isEmpty(queuePasien q);
/*Memerika queue kosong atau tidak*/

int queue_length(queuePasien q);
/*Memberikan panjang queue*/

boolean queue_isFull(queuePasien q);

void printQueue(queuePasien antrean, ListUser* dataUser, boolean printLuar);

int urutanDiLuarRuangan(queuePasien antrean, int idUser);

boolean isInQueue(queuePasien q, int id);

void destroyQueue(queuePasien* q);
#endif 