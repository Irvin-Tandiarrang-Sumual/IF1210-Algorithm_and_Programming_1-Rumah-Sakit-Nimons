#include "queue.h"
#include <stdio.h>
#include <stdlib.h>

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
    q->caps = 8;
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
    return queue_length(q) == q.caps;
}