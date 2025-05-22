#include <stdio.h>
#include <stdlib.h>
#include "stack_perut.h"

void createStackPerut(stackPerut* s) {
    s->idObat = malloc(MAX_OBAT * sizeof(int));
    if (s->idObat == NULL) {
        printf("[ERROR] malloc gagal pada stack perut\n");
        return;
    }
    s->top = 0;
}

void pushObat(stackPerut* s, int idObat) {
    if (s->top >= MAX_OBAT) {
        if (!expandStackPerut(s)) {
            printf("[ERROR] Stack perut penuh dan gagal expand!\n");
            return;
        }
    }
    s->idObat[s->top++] = idObat;
}
int popObat(stackPerut* s) {
    if (s->top == 0) return -1;
    return s->idObat[--s->top];
}


void printStackPerut(const stackPerut* s) {
    printf("===== ISI PERUT (Stack) =====\n");
    for (int i = s->top - 1; i >= 0; i--) {
        printf("%d. Obat ID = %d\n", s->top - i, s->idObat[i]);
    }
    if (s->top == 0) {
        printf("(Kosong)\n");
    }
}

void freeStackPerut(stackPerut* s) {
    free(s->idObat);
    s->top = 0;
}

boolean expandStackPerut(stackPerut* s) {
    int* temp = realloc(s->idObat, (s->top + 10) * sizeof(int));
    if (temp == NULL) return FALSE;
    s->idObat = temp;
    return TRUE;
}

