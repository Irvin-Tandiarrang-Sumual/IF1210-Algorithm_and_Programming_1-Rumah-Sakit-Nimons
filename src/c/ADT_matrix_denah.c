#include <stdio.h>
#include <stdlib.h>
#include "ADT_matrix_denah.h"

int** alokasiMatrixIdDokter(int row, int col){
    int** matrix = malloc(row * sizeof(int*));
    if (matrix == NULL){
        return NULL;
    }

    for (int i = 0; i < row; i++){
        matrix[i] = malloc(col * sizeof(int));
        if (matrix[i] == NULL){
            // Lgsg free semuanya karena gagal
            for (int j = 0; j < i; j++){
                free(matrix[j]);
            }
            free(matrix);
            return NULL;
        }
    }
    return matrix;
}

void freeMatrixIdDokter(int** rumahSakit, int row){
    for (int i = 0; i < row; i++){
        free(rumahSakit[i]);
    }
    free(rumahSakit);
}

void findRuanganDokter(int idDokter, Denah rumahSakit,int* row, int* col){
    for(int i = 0; i < rumahSakit.baris; i++){
        for (int j = 0; j <rumahSakit.kolom; j++){
            if (rumahSakit.dokterID[i][j] == idDokter){
                *row = i;
                *col = j;
                return;
            }
        }
    }
    *row = UNEXISTS;
    *col = UNEXISTS;
}

void freeQueueDiRuangan(Denah rumahSakit, HashMapDokterQueue* maps){
    for (int i = 0; i < rumahSakit.baris; i++){
        for(int j = 0; j < rumahSakit.kolom; j++){
            if(rumahSakit.dokterID[i][j] != UNEXISTS){
                queuePasien* antrean = getHashMapDokterKeQueue(maps, rumahSakit.dokterID[i][j]);
                destroyQueue(antrean);
            }
        }
    }
}