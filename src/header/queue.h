#ifndef QUEUE_H
#define QUEUE_H

#include "algorithm.h"
#include "creator.h"
#include "display.h"
#include "file_handler.h"
#include "matrix_denah.h"
#include "struct.h"
#include "validator.h"

void createQueue(queuePasien* pasien);
/*Membuat queue dengan size minimal 8*/

boolean expandQueue(queuePasien* pasien);
/*Melakukan expand terhadap queue yang penuh*/

void enqueue(queuePasien* pasien, int id);
/*Melakukan enqueue*/

void dequeue(queuePasien* pasien);
/*Melakukan dequeue*/

boolean isFull(queuePasien pasien);
/*Memeriksa queue penuh atau tidak*/

boolean isEmpty(queuePasien pasien);
/*Memerika queue kosong atau tidak*/

void destroyQueue(queuePasien* pasien);
/*Membebaskan queue*/

int queueLength(queuePasien pasien);
/*Memberikan panjang queue*/


#endif 