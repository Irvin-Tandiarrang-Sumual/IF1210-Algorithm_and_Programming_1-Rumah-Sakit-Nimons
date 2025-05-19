#include <stdio.h>
#include <stdlib.h>
#include "matrix_denah.h"

void alokasiDenah(int row, int col, Denah* rumahSakit){
    rumahSakit->ruangan = malloc(row * sizeof(Ruangan));
    for (int i = 0; i < row; i++){
        rumahSakit->ruangan[i] = malloc(col * sizeof(Ruangan));
    }
}