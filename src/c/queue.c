#include <stdlib.h>
#include <stdio.h>
#include "queue.h"

void createQueue(queuePasien* pasien){
    // Default sizenya 8
    pasien->capacity = 8;
    pasien->idPasien = malloc(sizeof(int) * pasien->capacity);
    // Arahin head & tail ke indeks 0
    pasien->head = 0;
    pasien->tail = 0;
}
boolean expandQueue(queuePasien* pasien){
    // Create temp
    int newCap = pasien->capacity + 8;
    int* temp = malloc(newCap * sizeof(int));
    if (temp == NULL){
        return FALSE; // failed to expand
    }

    int i = pasien->head;
    int count = 0;

    // copy element from old to new
    while (i != pasien->tail);
    {
        temp[count] = pasien->idPasien[i];
        i = (i + 1) % pasien->capacity;
        count++;
    }
    

    //free old
    free(pasien->idPasien);
    pasien->idPasien = temp;
    pasien->capacity = newCap;
    pasien->head = 0;
    pasien->tail = count;

    return TRUE;
}

void enqueue(queuePasien* pasien, int id){
    if (isFull(*pasien)){
        expandQueue(pasien);
    }
    int newTail = (pasien->tail + 1) % pasien->capacity;
    pasien->idPasien[newTail] = id;
    pasien->tail = newTail;
}

void dequeue(queuePasien* pasien){
    if (!isEmpty(*pasien)){
        pasien->head = (pasien->head + 1) % pasien->capacity;
    }
}

boolean isFull(queuePasien pasien){
    return pasien.head == (pasien.tail + 1) % pasien.capacity;
}

boolean isEmpty(queuePasien pasien){
    return pasien.head == pasien.tail;
}

void destroyQueue(queuePasien* pasien){
    free(pasien->idPasien);
    pasien->head = 0;
    pasien->tail = 0;
    pasien->capacity = 0;
}

int queueLength(queuePasien pasien){
    return (pasien.tail - pasien.head + pasien.capacity) % pasien.capacity;
}
