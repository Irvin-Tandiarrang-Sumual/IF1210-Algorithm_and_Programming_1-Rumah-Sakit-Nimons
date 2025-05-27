#include <stdio.h>
#include <stdlib.h>
#include "ADT_penyakit.h"

void mergePenyakitByID(ListPenyakit* dataPenyakit, int left, int mid, int right){
    // Nentuin size masing-masing sublist
    int leftSub = mid - left + 1;
    int rightSub = right - mid;

    // Mindahin dari list utama ke bagian kiri maupun kanan
    penyakit* leftArr = malloc(leftSub * sizeof(penyakit));
    penyakit* rightArr = malloc(rightSub * sizeof(penyakit));

    for (int i = 0; i < leftSub; i++) {
        leftArr[i] = dataPenyakit->buffer[left + i];
    }

    for (int i = 0; i < rightSub; i++) {
        rightArr[i] = dataPenyakit->buffer[mid + 1 + i];
    }

    // Merge listnya kembali
    int i = 0;
    int j = 0;
    int k = left;

    // Masukkan balik ke list awal
    while (i < leftSub && j < rightSub){
        if (leftArr[i].id <= rightArr[j].id){
            dataPenyakit->buffer[k] = leftArr[i];
            i++;
        } else {
            dataPenyakit->buffer[k] = rightArr[j];
            j++;
        }
        k++;
    }

    // Masukkan sisanya
    while (i < leftSub){
        dataPenyakit->buffer[k++] = leftArr[i++];
    }

    while (j < rightSub){
        dataPenyakit->buffer[k++] = rightArr[j++];
    }

    // Free biar ga memory leak
    free(leftArr);
    free(rightArr);
}

void mergeSortPenyakitByID(ListPenyakit* dataPenyakit, int left, int right){
    // Recursive
    if (left < right){
        int mid = (left + right) / 2;
        mergeSortPenyakitByID(dataPenyakit, left, mid);       // Kiri
        mergeSortPenyakitByID(dataPenyakit, mid + 1, right);   // Kanan
        mergePenyakitByID(dataPenyakit, left, mid, right);    
    }
}

int binarySearchPenyakitByID(ListPenyakit* dataPenyakit, int left, int right, int target){
    while (left <= right){
        int mid = (left + right) / 2;
        if (dataPenyakit->buffer[mid].id == target){
            return mid; // Found
        } else if (dataPenyakit->buffer[mid].id > target){
            right = mid - 1; // Kiri
        } else {
            left = mid + 1; // Kanan
        }
    }
    return UNEXISTS; 
}

void mergeStringPenyakit(ListPenyakit* dataPenyakit, int left, int mid, int right) {
    // Tentukan size masing-masing sublist
    int leftSub = mid - left + 1;
    int rightSub = right - mid;

    // Pindahkan data ke list kiri dan kanan sementara
    penyakit* leftArr = malloc(leftSub * sizeof(penyakit));
    penyakit* rightArr = malloc(rightSub * sizeof(penyakit));

    for (int i = 0; i < leftSub; i++) {
        leftArr[i] = dataPenyakit->buffer[left + i];
    }
    for (int j = 0; j < rightSub; j++) {
        rightArr[j] = dataPenyakit->buffer[mid + 1 + j];
    }

    // Gabungkan kembali ke list utama
    int i = 0;
    int j = 0;
    int k = left;

    while (i < leftSub && j < rightSub) {
        if (compareInSensitive(leftArr[i].nama_penyakit, rightArr[j].nama_penyakit) <= 0) {
            dataPenyakit->buffer[k] = leftArr[i];
            i++;
        } else {
            dataPenyakit->buffer[k] = rightArr[j];
            j++;
        }
        k++;
    }

    // Salin sisa elemen jika masih ada
    while (i < leftSub) {
        dataPenyakit->buffer[k] = leftArr[i];
        i++;
        k++;
    }

    while (j < rightSub) {
        dataPenyakit->buffer[k] = rightArr[j];
        j++;
        k++;
    }

    free(leftArr);
    free(rightArr);
}


void mergeSortStringPenyakit(ListPenyakit* dataPenyakit, int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSortStringPenyakit(dataPenyakit, left, mid);       // kiri
        mergeSortStringPenyakit(dataPenyakit, mid + 1, right);  // kanan
        mergeStringPenyakit(dataPenyakit, left, mid, right);    // gabungkan
    }
}

int binarySearchStringPenyakit(penyakit* data, int left, int right, String target) {
    // Precondition: Array dalam urutan ascending berdasarkan nama_penyakit
    while (left <= right) {
        int mid = (left + right) / 2;

        int compareResult = compareInSensitive(target, data[mid].nama_penyakit);

        // Cek apakah ketemu
        if (compareResult == 0) {
            return mid;
        } else if (compareResult < 0) {
            // Cari di sebelah kiri
            right = mid - 1;
        } else {
            // Cari di sebelah kanan
            left = left + 1;
        }
    }

    return UNEXISTS; // Tidak ditemukan
}

boolean expandPenyakitBuffer(ListPenyakit* dataPenyakit) {
    int newCapacity = dataPenyakit->capacity * 2;
    penyakit* newBuffer = malloc(newCapacity * sizeof(penyakit));
    if (newBuffer == NULL){
        return FALSE;
    }

    for (int i = 0; i < dataPenyakit->nEff; i++) {
        newBuffer[i] = dataPenyakit->buffer[i]; 
    }

    free(dataPenyakit->buffer);
    dataPenyakit->buffer = newBuffer;
    dataPenyakit->capacity = newCapacity;
    return TRUE;
}

void freeListPenyakit(ListPenyakit* DataPenyakit) {
    for (int i = 0; i < DataPenyakit->nEff; i++) {
        if (DataPenyakit->buffer[i].nama_penyakit.data != NULL) {
            free(DataPenyakit->buffer[i].nama_penyakit.data);
            DataPenyakit->buffer[i].nama_penyakit.data = NULL;
        }
    }
    if (DataPenyakit->buffer != NULL) {
        free(DataPenyakit->buffer);
        DataPenyakit->buffer = NULL;
    }
    DataPenyakit->capacity = 0;
    DataPenyakit->nEff = 0;
}
void createPenyakit(penyakit* p) {
    createString(&p->nama_penyakit);

    p->id = 0;
    p->suhu_tubuh_min = 0.0f;
    p->suhu_tubuh_max = 0.0f;
    p->tekanan_darah_sistolik_min = 0;
    p->tekanan_darah_sistolik_max = 0;
    p->tekanan_darah_diastolik_min = 0;
    p->tekanan_darah_diastolik_max = 0;
    p->detak_jantung_min = 0;
    p->detak_jantung_max = 0;
    p->saturasi_oksigen_min = 0.0f;
    p->saturasi_oksigen_max = 0.0f;
    p->kadar_gula_darah_min = 0;
    p->kadar_gula_darah_max = 0;
    p->berat_badan_min = 0.0f;
    p->berat_badan_max = 0.0f;
    p->tinggi_badan_min = 0;
    p->tinggi_badan_max = 0;
    p->kadar_kolesterol_min = 0;
    p->kadar_kolesterol_max = 0;
    p->trombosit_min = 0;
    p->trombosit_max = 0;
}
