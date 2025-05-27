#include <stdio.h>
#include <stdlib.h>
#include "ADT_obat.h"

void mergeObatByID(ListObat* dataObat, int left, int mid, int right){
    // Nentuin size masing-masing sublist
    int leftSub = mid - left + 1;
    int rightSub = right - mid;

    // Mindahin dari list utama ke bagian kiri maupun kanan
    obat* leftArr = malloc(leftSub * sizeof(obat));
    obat* rightArr = malloc(rightSub * sizeof(obat));

    for (int i = 0; i < leftSub; i++) {
        leftArr[i] = dataObat->buffer[left + i];
    }

    for (int i = 0; i < rightSub; i++) {
        rightArr[i] = dataObat->buffer[mid + 1 + i];
    }

    // Merge listnya kembali
    int i = 0;
    int j = 0;
    int k = left;

    // Masukkan balik ke list awal
    while (i < leftSub && j < rightSub){
        if (leftArr[i].obat_id <= rightArr[j].obat_id){
            dataObat->buffer[k] = leftArr[i];
            i++;
        } else {
            dataObat->buffer[k] = rightArr[j];
            j++;
        }
        k++;
    }

    // Masukkan sisanya
    while (i < leftSub){
        dataObat->buffer[k++] = leftArr[i++];
    }

    while (j < rightSub){
        dataObat->buffer[k++] = rightArr[j++];
    }

    // Free biar ga memory leak
    free(leftArr);
    free(rightArr);
}

void mergeSortObatByID(ListObat* dataObat, int left, int right){
    // recursive
    if (left < right){
        int mid = (left + right) / 2;
        mergeSortObatByID(dataObat, left, mid);       // Kiri
        mergeSortObatByID(dataObat, mid + 1, right);   // Kanan
        mergeObatByID(dataObat, left, mid, right);   
    }
}

int binarySearchObatByID(ListObat* dataObat, int left, int right, int target){
    while (left <= right){
        int mid = (left + right) / 2;
        if (dataObat->buffer[mid].obat_id == target){
            return mid; // Found
        } else if (dataObat->buffer[mid].obat_id > target){
            right = mid - 1; // Kiri
        } else {
            left = mid + 1; // Kanan
        }
    }
    return UNEXISTS; 
}

boolean expandObatBuffer(ListObat* dataObat){
    dataObat->capacity *= 2;
    obat* temp = realloc(dataObat->buffer, dataObat->capacity * sizeof(obat));
    if (temp == NULL) {
        return FALSE; // Failed to expand
    }
    dataObat->buffer = temp;
    return TRUE; // Success
}

void freeListObat(ListObat* DataObat){
    for (int i = 0; i < DataObat->nEff; i++){
        freeString(&DataObat->buffer[i].nama_obat);
    }
    free(DataObat->buffer);
    DataObat->buffer = NULL;
}

void createObat(obat* o) {
    obat new = {
        .obat_id = 0,
    };
    *o = new;
    createString(&o->nama_obat);
}