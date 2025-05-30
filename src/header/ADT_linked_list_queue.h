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
/* membuat node baru untuk antrean pasien berdasarkan ID pasien */

void createQueue(queuePasien *q);
/* Membuat antrean kosong */

void enqueue(queuePasien *q, int id);
/*Melakukan enqueue*/

void dequeue(queuePasien *q, int *id);
/*Melakukan dequeue*/

boolean queue_isEmpty(queuePasien q);
/*Memerika queue kosong atau tidak*/

int queue_length(queuePasien q);
/*Memberikan panjang queue*/

boolean queue_isFull(queuePasien q);
/* Mengecek apakah antrean penuh */

void printQueue(queuePasien antrean, ListUser* dataUser, boolean printLuar);
/* Menampilkan isi antrean ke layar */

int urutanDiLuarRuangan(queuePasien antrean, int idUser);
/* Mengembalikan urutan pasien dengan ID tertentu yang masih menunggu di luar ruangan */

boolean isInQueue(queuePasien q, int id);
/* Mengecek apakah pasien dengan ID tertentu ada dalam antrean */

void destroyQueue(queuePasien* q);
/* Mengosongkan antrean dan membebaskan semua memori yang digunakan */

#endif 