#include "ADT_list_dinamik.h"
#include <stdio.h>
#include <stdlib.h>

void createListDinamik(ListDinamik* l, int capacity) {
    if (capacity > 0) {
        l->buffer = malloc(capacity * sizeof(int));
        for (int i = 0; i < capacity; i++) {
            l->buffer[i] = UNEXISTS;
        }
    } else {
        l->buffer = NULL;
    }
    l->capacity = capacity;
    l->nEff = 0;
}


void dealokasiListDinamik(ListDinamik* l) {
    if (l == NULL){
        return;
    }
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
    // Jika penuh, expand dulu
    if (isFullListDinamik(*l)) {
        if (!expandListDinamik(l)) {
            printf("Am here\n");
            printf("Gagal expand ListDinamik\n");
            return;
        }
    }

    // Masukkan ke slot pertama yang kosong (UNEXISTS)
    for (int i = 0; i < l->capacity; i++) {
        if (l->buffer[i] == UNEXISTS) {
            l->buffer[i] = val;
            l->nEff++;
            return;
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

void setElmtListDinamik(ListDinamik* l, int idx, int val) {
    // Expand jika kapasitas belum cukup
    while (idx >= l->capacity) {
        if (!expandListDinamik(l)) {
            printf("Gagal expand ListDinamik\n");
            return;
        }
    }

    // Set elemen pada indeks
    l->buffer[idx] = val;

    // Perbarui nEff jika diperlukan
    if (idx >= l->nEff) {
        l->nEff = idx + 1;
    }
}

int lengthListDinamik(ListDinamik l) {
    return l.nEff;
}

boolean expandListDinamik(ListDinamik* l) {
    int oldCapacity = l->capacity;
    int newCapacity = oldCapacity * 2;
    
    int* temp = realloc(l->buffer, newCapacity * sizeof(int));
    if (temp == NULL) {
        return FALSE; // gagal expand
    }

    // Inisialisasi elemen tambahan ke UNEXISTS
    for (int i = oldCapacity; i < newCapacity; i++) {
        temp[i] = UNEXISTS;
    }

    l->buffer = temp;
    l->capacity = newCapacity;
    return TRUE; // berhasil expand
}


int deleteElmtListDinamik(ListDinamik* l, int idx) {
    if (idx < 0 || idx >= l->nEff) {
        return -1; // indeks tidak valid
    }

    int id = l->buffer[idx];

    for (int i = idx; i < l->nEff - 1; i++) {
        l->buffer[i] = l->buffer[i + 1];
    }

    l->buffer[l->nEff - 1] = UNEXISTS;
    l->nEff--;

    return id;
}

void copyListDinamik(ListDinamik lIn, ListDinamik* lOut) {
    // Alokasi buffer untuk lOut
    if (lOut->buffer != NULL) {
        free(lOut->buffer);
    }
    lOut->capacity = lIn.capacity;
    lOut->nEff = lIn.nEff;
    lOut->buffer = malloc(lIn.capacity * sizeof(int));

    if (lOut->buffer == NULL) {
        printf("Gagal mengalokasi memori untuk copy ListDinamik\n");
        lOut->capacity = 0;
        lOut->nEff = 0;
        return;
    }

    // Salin seluruh elemen (termasuk UNEXISTS)
    for (int i = 0; i < lIn.capacity; i++) {
        lOut->buffer[i] = lIn.buffer[i];
    }
}

