#include <stdio.h>
#include <stdlib.h>
#include "matrix_denah.h"

Ruangan** alokasiMatrixRuangan(int row, int col){
    Ruangan** matrix = malloc(row * sizeof(Ruangan*));
    if (matrix == NULL){
        return NULL;
    }

    for (int i = 0; i < row; i++){
        matrix[i] = malloc(col * sizeof(Ruangan));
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

void freeMatrixRuangan(Ruangan** rumahSakit, int row){
    for (int i = 0; i < row; i++){
        free(rumahSakit[i]);
    }
    free(rumahSakit);
}

void findRuanganDokter(int idDokter, Denah rumahSakit,int* row, int* col){
    for(int i = 0; i < rumahSakit.baris; i++){
        for (int j = 0; j <rumahSakit.kolom; j++){
            if (rumahSakit.ruangan[i][j].dokterID == idDokter){
                *row = i;
                *col = j;
                return;
            }
        }
    }
    *row = UNEXISTS;
    *col = UNEXISTS;
}

void masukkanPasienKeRuangan(Denah* rumahSakit, int rowRuangan, int colRuangan){
    // pindahin kalo ga full
    int tempIDPasien;
    while (rumahSakit->ruangan[rowRuangan][colRuangan].jumlahPasien < rumahSakit->kapasitas
            && !queue_isEmpty(rumahSakit->ruangan[rowRuangan][colRuangan].antreanPasien))
    {
        dequeue(&rumahSakit->ruangan[rowRuangan][colRuangan].antreanPasien, &tempIDPasien);
        rumahSakit->ruangan[rowRuangan][colRuangan].pasienID[rumahSakit->ruangan[rowRuangan][colRuangan].jumlahPasien] = tempIDPasien;
        rumahSakit->ruangan[rowRuangan][colRuangan].jumlahPasien++;
    } 
}