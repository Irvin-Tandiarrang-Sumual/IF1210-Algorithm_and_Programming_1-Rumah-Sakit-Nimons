#include <stdio.h>
#include <stdlib.h>
#include "ADT_stack_perut.h"

void createStackPerut(stackPerut* s, int kapasitasAwal) {
    if (kapasitasAwal > 0) {
        s->idObat = malloc(sizeof(int) * kapasitasAwal);
    } else {
        s->idObat = NULL;
    }
    s->kapasitas = kapasitasAwal;
    s->top = UNEXISTS;
}

void pushObat(stackPerut* s, int idObat) {
    if (stackPerutIsFull(*s)) {
        if (!expandStackPerut(s)) {
            printf("[ERROR] Stack perut penuh dan gagal expand!\n");
            return;
        }
    }
    s->top++;
    s->idObat[s->top] = idObat;
}
boolean popObat(stackPerut* s, int* idObat) {
    if (stackPerutIsEmpty(*s)) {
        return FALSE;
    }
    *idObat = s->idObat[s->top];
    s->top--;
    return TRUE;
}

boolean stackPerutIsFull(stackPerut s){
    return (s.kapasitas - 1 == s.top);
}

boolean stackPerutIsEmpty(stackPerut s){
    return s.top == UNEXISTS;
}


void printStackPerut(stackPerut* s) {
    printf("===== ISI PERUT (Stack) =====\n");
    if (stackPerutIsEmpty(*s)) {
        printf("(Kosong)\n");
        return;
    }

    for (int i = s->top ; i >= 0; i--) {
        printf("%d. Obat ID = %d\n", s->top - i, s->idObat[i]);
    }
}

void freeStackPerut(stackPerut* s) {
    if (s != NULL && s->idObat != NULL) {
        free(s->idObat);
        s->idObat = NULL;
    }
    s->kapasitas = 0;
    s->top = UNEXISTS;
}

boolean expandStackPerut(stackPerut* s) {
    int newCapacity = s->kapasitas * 2;
    int* temp = realloc(s->idObat, newCapacity * sizeof(int));
    if (temp == NULL){
        return FALSE;
    } 
    s->idObat = temp;
    s->kapasitas = newCapacity;
    return TRUE;
}
int stackPerutLength(stackPerut s){
    return s.top + 1;
}