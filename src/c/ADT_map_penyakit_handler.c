#include <stdio.h>
#include <stdlib.h>
#include "ADT_map_penyakit_handler.h"

void insertObatID(PenyakitObatMap* map, int idObat, int urutanMinum){
    // Kalo penuh, alokasikan ulang
    if (map->jumlahObat == map->kapasitasObat){
        map->kapasitasObat += 4;
        map->obatID = realloc(map->obatID, map->kapasitasObat * sizeof(int));
    }
    map->obatID[urutanMinum - 1] = idObat;
    map->jumlahObat++;
}

void mergeMapPenyakitByID(ListMapPenyakitObat* dataMapPenyakit, int left, int mid, int right){
    // Nentuin size masing-masing sublist
    int leftSub = mid - left + 1;
    int rightSub = right - mid;

    // Mindahin dari list utama ke bagian kiri maupun kanan
    PenyakitObatMap* leftArr = malloc(leftSub * sizeof(PenyakitObatMap));
    PenyakitObatMap* rightArr = malloc(rightSub * sizeof(PenyakitObatMap));

    for (int i = 0; i < leftSub; i++) {
        leftArr[i] = dataMapPenyakit->buffer[left + i];
    }

    for (int i = 0; i < rightSub; i++) {
        rightArr[i] = dataMapPenyakit->buffer[mid + 1 + i];
    }

    // Merge listnya kembali
    int i = 0;
    int j = 0;
    int k = left;

    // Masukkan balik ke list awal
    while (i < leftSub && j < rightSub){
        if (leftArr[i].penyakitID <= rightArr[j].penyakitID){
            dataMapPenyakit->buffer[k] = leftArr[i];
            i++;
        } else {
            dataMapPenyakit->buffer[k] = rightArr[j];
            j++;
        }
        k++;
    }

    // Masukkan sisanya
    while (i < leftSub){
        dataMapPenyakit->buffer[k] = leftArr[i];
        i++;
        k++;
    }

    while (j < rightSub){
        dataMapPenyakit->buffer[k] = rightArr[j];
        j++;
        k++;
    }

    // Free biar ga memory leak
    free(leftArr);
    free(rightArr);
}

void mergeSortMapPenyakitByID(ListMapPenyakitObat* dataMapPenyakit, int left, int right){
    // Recursive
    if (left < right){
        int mid = (left + right) / 2;
        mergeSortMapPenyakitByID(dataMapPenyakit, left, mid); // kiri
        mergeSortMapPenyakitByID(dataMapPenyakit, mid + 1, right); // kanan
        mergeMapPenyakitByID(dataMapPenyakit, left, mid, right); // gabungkan
    }
}

int binarySearchPenyakitID(ListMapPenyakitObat* maps, int left, int right, int target) {
    while (left <= right) {
        int mid = (left + right) / 2;
        if (maps->buffer[mid].penyakitID == target) {
            return mid; // Found
        } else if (maps->buffer[mid].penyakitID > target) {
            right = mid - 1; // Cari di kiri
        } else {
            left = mid + 1; // Cari di kanan
        }
    }
    return UNEXISTS; 
}

boolean expandObatPenyakitBuffer(ListMapPenyakitObat* maps){
    maps->capacity *= 2;
    PenyakitObatMap* temp = realloc(maps->buffer, maps->capacity * sizeof(PenyakitObatMap));
    if (temp == NULL) {
        return FALSE; // Failed to expand
    }
    maps->buffer = temp;
    return TRUE; // Success
}