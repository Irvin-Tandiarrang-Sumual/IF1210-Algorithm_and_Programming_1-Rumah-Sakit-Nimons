#include "ADT_list_dinamik.h"
#include <stdio.h>
#include <stdlib.h>

void createListDinamik(ListDinamik* l, int capacity) {
    l->buffer = malloc(capacity * sizeof(int));
    l->capacity = capacity;
    l->nEff = 0;
    for (int i = 0; i < capacity; i++) {
        l->buffer[i] = UNEXISTS;
    }
}

void dealokasiListDinamik(ListDinamik* l) {
    free(l->buffer);
    l->buffer = NULL;
    l->capacity = 0;
    l->nEff = 0;
}

boolean isEmptyListDinamik(ListDinamik l) {
    return l.nEff == 0;
}

boolean isFullListDinamik(ListDinamik l) {
    return l.nEff == l.capacity;
}

void insertListDinamik(ListDinamik* l, int val) {
    if (!isFullListDinamik(*l)) {
        for (int i = 0; i < l->capacity; i++) {
            if (l->buffer[i] == UNEXISTS) {
                l->buffer[i] = val;
                l->nEff++;
                break;
            }
        }
    }
}

void deleteValListDinamik(ListDinamik* l, int val) {
    for (int i = 0; i < l->capacity; i++) {
        if (l->buffer[i] == val) {
            l->buffer[i] = UNEXISTS;
            l->nEff--;
            break; 
        }
    }
}

int getElmtListDinamik(ListDinamik l, int idx) {
    if (idx >= 0 && idx < l.capacity) {
        return l.buffer[idx];
    }
    return UNEXISTS;
}

void setElmtListDinamik(ListDinamik* l, int idx, int val){
    if (idx >= l->capacity){
        while (idx >= l->capacity){
            expandListDinamik(l);
        }
    }

    if (idx >= l->nEff){
        // Fill the gap with UNEXISTS or dummy
        for (int i = l->nEff; i < idx; i++){
            l->buffer[i] = UNEXISTS;
        }
        l->nEff = idx + 1;
    }

    l->buffer[idx] = val;
    if (idx >= l->nEff){
        l->nEff = idx + 1;
    }
}

int lengthListDinamik(ListDinamik l) {
    return l.nEff;
}

boolean expandListDinamik(ListDinamik* l) {
    int newCapacity = l->capacity * 2;
    int* temp = realloc(l->buffer, newCapacity * sizeof(int));
    if (temp == NULL) {
        return FALSE; // gagal expand
    }
    l->buffer = temp;
    l->capacity = newCapacity;
    return TRUE; // berhasil
}
