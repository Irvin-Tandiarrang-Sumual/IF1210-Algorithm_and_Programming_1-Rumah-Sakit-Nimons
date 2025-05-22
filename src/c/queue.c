#include <stdlib.h>
#include <stdio.h>
#include "queue.h"

queueAddress newNodePasien(int id)
{
    queueAddress new = (queueAddress)malloc(sizeof(queuePasien));
    if (new != NULL) {
        INFO(new) = UNEXISTS;
        NEXT(new) = NULL;
    }
    return new;
}

void createQueue(queuePasien *q)
{
    ADDR_HEAD(*q) = NULL;
    ADDR_TAIL(*q) = NULL;
}

boolean queue_isEmpty(queuePasien q)
{
    return (ADDR_HEAD(q) == NULL && ADDR_TAIL(q) == NULL);
}

int queue_length(queuePasien q)
{
    if (queue_isEmpty(q)) {
        return 0;
    }
    else {
        queueAddress p = ADDR_HEAD(q);
        int count = 1;
        while (p != ADDR_TAIL(q)) {
            count++;
            p = NEXT(p);
        }
        return count;
    }
}

void enqueue(queuePasien *q, int id)
{
    queueAddress p;
    p = newNodePasien(id);
    if (p != NULL) {
        if (queue_isEmpty(*q)) {
            ADDR_HEAD(*q) = p;
        }
    }
    else {
        NEXT(ADDR_TAIL(*q)) = p;
    }
    ADDR_TAIL(*q) = p;
}

void dequeue(queuePasien *q, int *id)
{
    queueAddress p;
    *id = HEAD(*q);
    p = ADDR_HEAD(*q);
    ADDR_HEAD(*q) = NEXT(ADDR_HEAD(*q));
    if (ADDR_HEAD(*q) == NULL) {
        ADDR_TAIL(*q) = NULL;
    }
    NEXT(p) = NULL;
    free(p);
}

boolean queue_isFull(queuePasien q)
{
    return queue_length(q) == q.kapasitasTotal;
}

void printQueue(queuePasien antrean, ListUser* dataUser, boolean printLuar){
    queueAddress current = ADDR_HEAD(antrean);
    int nomor = 1;
    int kapasitasDalam = antrean.kapasitasRuangan;

    printf(">> Pasien dalam ruangan:\n");
    while (nomor <= kapasitasDalam && current != NULL)
    {
        // cari id user
        int idPasien = binarySearchID(dataUser->buffer, 0, dataUser->nEff - 1, current->id);
        if (idPasien!= UNEXISTS) {
            printf("  %d. %s (ID %d)\n", nomor, dataUser->buffer[idPasien].username.data, current->id);
        } else {
            printf("  %d. (ID %d tidak ditemukan)\n", nomor, current->id);
        }
        current = current->next;
        nomor++;
    
    
    }

    if (nomor == 1) { // artinya kosong
        printf("  (Tidak ada pasien dalam ruangan)\n");
    }

    if (printLuar){
        printf(">> Pasien di luar ruangan:\n");
        int luarNomor = 1;
        while (current != NULL) {
            int idx = binarySearchID(dataUser->buffer, 0, dataUser->nEff - 1, current->id);
            if (idx != UNEXISTS) {
                printf("  %d. %s (ID %d)\n", luarNomor, dataUser->buffer[idx].username.data, current->id);
            } else {
                printf("  %d. (ID %d tidak ditemukan)\n", luarNomor, current->id);
            }
            current = current->next;
            luarNomor++;
        }

        if (luarNomor == 1) {
            printf("  (Tidak ada pasien di luar ruangan)\n");
        }
    }
}