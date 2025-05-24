#include <stdlib.h>
#include <stdio.h>
#include "ADT_linked_list_queue.h"

queueAddress newNodePasien(int id)
{
    queueAddress new = malloc(sizeof(QueueNode));
    if (new != NULL) {
        new->id = id;
        new->next = NULL;
    }
    return new;
}

void createQueue(queuePasien *q)
{
    q->addrHead = NULL;
    q->addrTail = NULL;
}

boolean queue_isEmpty(queuePasien q)
{
    return (q.addrHead == NULL && q.addrTail == NULL);
}

int queue_length(queuePasien q)
{
    if (queue_isEmpty(q)) {
        return 0;
    }
    else {
        int count = 0;
        queueAddress p = q.addrHead;
        while (p != NULL) {
            count++;
            p = p->next;
        }
        return count;
    }
}

void enqueue(queuePasien *q, int id)
{
    queueAddress p = newNodePasien(id);
    if (p != NULL) {
        if (queue_isEmpty(*q)) {
           q->addrHead = p;
           q->addrTail = p;
        } else {
            q->addrTail->next = p;
            q->addrTail = p;
        }
    }
}

void dequeue(queuePasien *q, int *id)
{
    if (!queue_isEmpty(*q)){
        queueAddress temp = q->addrHead;
        *id = temp->id;
        q->addrHead = temp->next;
        if(q->addrHead == NULL){
            q->addrTail = NULL;
        }
        free(temp);

    }
}

boolean queue_isFull(queuePasien q)
{
    return queue_length(q) == q.kapasitas;
}

void printQueue(queuePasien antrean, ListUser* dataUser) {
    queueAddress current = antrean.addrHead;
    int nomor = 1;

    printf(">> Daftar antrean pasien:\n");
    while (current != NULL) {
        int idPasien = binarySearchID(dataUser->buffer, 0, dataUser->nEff - 1, current->id);
        if (idPasien != UNEXISTS) {
            printf("  %d. %s (ID %d)\n", nomor, dataUser->buffer[idPasien].username.data, current->id);
        } else {
            printf("  %d. (ID %d tidak ditemukan)\n", nomor, current->id);
        }
        current = current->next;
        nomor++;
    }

    if (nomor == 1) {
        printf("  (Tidak ada pasien dalam antrean)\n");
    }

    printf("---\n");
}

int urutanAntrean(queuePasien antrean, int idUser) {
    queueAddress current = antrean.addrHead;
    int posisi = 1;

    while (current != NULL) {
        if (current->id == idUser) {
            return posisi;
        }
        current = current->next;
        posisi++;
    }

    return UNEXISTS; // pasien tidak ditemukan
}