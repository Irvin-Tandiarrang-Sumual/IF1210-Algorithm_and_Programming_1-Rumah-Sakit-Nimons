#ifndef QUEUE_H
#define QUEUE_H

#include "algorithm.h"
#include "creator.h"
#include "display.h"
#include "file_handler.h"
#include "map_dokter_queue.h"
#include "matrix_denah.h"
#include "struct.h"
#include "validator.h"

queueAddress newNodePasien(int id);

void createQueue(queuePasien *q, int caps, int queueInRoom);

void enqueue(queuePasien *q, int id);
/*Melakukan enqueue*/

void dequeue(queuePasien *q, int *id);
/*Melakukan dequeue*/

boolean queue_isEmpty(queuePasien q);
/*Memerika queue kosong atau tidak*/

int queue_length(queuePasien q);
/*Memberikan panjang queue*/

boolean queue_isFull_ruangan(queuePasien q);

boolean queue_isFull_total(queuePasien q);

void printQueue(queuePasien antrean, ListUser* dataUser, boolean printLuar);
#endif 






