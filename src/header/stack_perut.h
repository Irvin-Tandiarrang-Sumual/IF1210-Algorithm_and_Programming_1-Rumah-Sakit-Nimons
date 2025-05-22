#ifndef STACK_PERUT_H
#define STACK_PERUT_H

#define MAX_OBAT 100

#include "algorithm.h"
#include "creator.h"
#include "display.h"
#include "file_handler.h"
#include "matrix_denah.h"
#include "validator.h"

typedef struct {
    int* idObat;
    int top;
} stackPerut;

// Inisialisasi stack perut
void createStackPerut(stackPerut* s);

// Push obat ke perut
void pushObat(stackPerut* s, int idObat);

// Pop obat dari perut, return -1 jika kosong
int popObat(stackPerut* s);

// Lihat isi stack perut
void printStackPerut(const stackPerut* s);

// Dealokasi stack perut
void freeStackPerut(stackPerut* s);

boolean expandStackPerut(stackPerut* s);

#endif