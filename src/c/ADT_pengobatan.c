#include <stdio.h>
#include <stdlib.h>
#include "ADT_pengobatan.h"

void createListPengobatan(ListPengobatan* dataPengobatan, int capacity) {
    dataPengobatan->kapasitas = capacity;
    dataPengobatan->jumlahPemilikObat = 0;
    dataPengobatan->buffer = malloc(capacity * sizeof(pengobatan));
    for (int i = 0; i < capacity; i++) {
        createStackPerut(&dataPengobatan->buffer[i].obatDiminum, 0); // stack init
        dataPengobatan->buffer[i].aturanMinumObat = NULL;
        dataPengobatan->buffer[i].obatDimiliki.idObat = NULL;
        dataPengobatan->buffer[i].obatDimiliki.jumlahObat = 0;
        dataPengobatan->buffer[i].obatDimiliki.kapasitas = 0;
        dataPengobatan->buffer[i].idPemilik = 0; // atau nilai default
    }
}

boolean expandInventory(inventory* penyimpanan){
    penyimpanan->kapasitas += 4;
    int* temp = realloc(penyimpanan->idObat, penyimpanan->kapasitas* sizeof(int));
    if (temp == NULL)
    {
        return FALSE; // Failed to expand
    }
    penyimpanan->idObat = temp;
    return TRUE; // Success
}

int hapusObatDiInventory(inventory* inv, int pilihan) {
    if (pilihan < 1 || pilihan > inv->jumlahObat) {
        return -1;
    }
    int idx = pilihan - 1;
    int id = inv->idObat[idx];
    for (int j = idx; j < inv->jumlahObat - 1; j++) {
        inv->idObat[j] = inv->idObat[j + 1];
    }
    inv->idObat[inv->jumlahObat - 1] = UNEXISTS;
    inv->jumlahObat--;
    return id;
}

boolean expandPengobatanBuffer(ListPengobatan* dataPengobatan) {
    int newCapacity = dataPengobatan->kapasitas * 2;
    pengobatan* temp = realloc(dataPengobatan->buffer, newCapacity * sizeof(pengobatan));
    
    if (temp == NULL) {
        return FALSE; // failed to expand
    }
    
    dataPengobatan->buffer = temp;
    dataPengobatan->kapasitas = newCapacity;
    return TRUE;
}

void insertNewPemilikObat(ListPengobatan* dataPengobatan, int idPemilik){
    if (dataPengobatan->jumlahPemilikObat + 1 > dataPengobatan->kapasitas) {
        if (!(expandPengobatanBuffer(dataPengobatan))){
            printf("Gagal expand buffer pengobatan\n");
            return;
        }
    }
    dataPengobatan->buffer[dataPengobatan->jumlahPemilikObat].idPemilik = idPemilik;
    dataPengobatan->jumlahPemilikObat++;
    createStackPerut(&dataPengobatan->buffer[idPemilik].obatDiminum, 10);
}

boolean validateUrutanMinumObat(pengobatan milikPasien){
    int lenDiMinum = stackPerutLength(milikPasien.obatDiminum);
    if (milikPasien.obatDimiliki.jumlahObat != lenDiMinum){
        printf("Masih ada obat yang belum kamu habiskan, minum semuanya dulu yukk!\n");
        return FALSE;
    } else {
        for (int i = 0; i < lenDiMinum; i++){
            if (milikPasien.aturanMinumObat[i] != milikPasien.obatDiminum.idObat[i]){
                printf("Maaf, tapi kamu masih belum bisa pulang!\n");
                printf("Terdapat kesalahan urutan saat kamu meminum obat, silahkan meminta penawar pada dokter lain\n");
                return FALSE;
            }
        }
        return TRUE;
    }

}

int cariIndeksPemilikPengobatan(ListPengobatan dataPengobatan, int idPemilik){
    for (int i = 0; i < dataPengobatan.jumlahPemilikObat; i++){
        if (idPemilik == dataPengobatan.buffer[i].idPemilik){
            return i;
        }
    }
    return UNEXISTS;
}

boolean kembalikanObatKeInventory(ListPengobatan* dataPengobatan, int indeksPemilik, int idObat){
    if (dataPengobatan->buffer[indeksPemilik].obatDimiliki.jumlahObat == dataPengobatan->buffer[indeksPemilik].obatDimiliki.kapasitas) {
        if (!expandInventory(&dataPengobatan->buffer[indeksPemilik].obatDimiliki)) {
            printf("[ERROR] Gagal expand inventory saat menambahkan kembali obat.\n");
            return FALSE;
        }
    }
    for (int i = 0; i < dataPengobatan->buffer[indeksPemilik].obatDimiliki.kapasitas; i++){
        if (dataPengobatan->buffer[indeksPemilik].obatDimiliki.idObat[i] == UNEXISTS){
            dataPengobatan->buffer[indeksPemilik].obatDimiliki.idObat[i] = idObat;
            dataPengobatan->buffer[indeksPemilik].obatDimiliki.jumlahObat++;
            return TRUE;
        }
    }
    return FALSE;    
}

void tampilkanDaftarObat(ListPengobatan *dataPengobatan, int indeksPemilik, ListObat *dataObat) {
    printf("============ DAFTAR OBAT ============\n");
    for (int i = 0; i < dataPengobatan->buffer[indeksPemilik].obatDimiliki.jumlahObat; i++) {
        int idObat = dataPengobatan->buffer[indeksPemilik].obatDimiliki.idObat[i];
        if (idObat != UNEXISTS){
            int indeksObat = binarySearchObatByID(dataObat, 0, dataObat->nEff - 1, idObat);
            if (indeksObat != UNEXISTS) {
                printf("%d. %s\n", i + 1, dataObat->buffer[indeksObat].nama_obat.data);
            } 
        }
    }
}

void mergePengobatanByID(ListPengobatan* dataPengobatan, int left, int mid, int right){
    // Nentuin size masing-masing sublist
    int leftSub = mid - left + 1;
    int rightSub = right - mid;

    // Mindahin dari list utama ke bagian kiri maupun kanan
    pengobatan* leftArr = malloc(leftSub * sizeof(pengobatan));
    pengobatan* rightArr = malloc(rightSub * sizeof(pengobatan));

    for (int i = 0; i < leftSub; i++) {
        leftArr[i] = dataPengobatan->buffer[left + i];
    }

    for (int i = 0; i < rightSub; i++) {
        rightArr[i] = dataPengobatan->buffer[mid + 1 + i];
    }

    // Merge listnya kembali
    int i = 0;
    int j = 0;
    int k = left;

    // Masukkan balik ke list awal
    while (i < leftSub && j < rightSub){
        if (leftArr[i].idPemilik <= rightArr[j].idPemilik){
            dataPengobatan->buffer[k] = leftArr[i];
            i++;
        } else {
            dataPengobatan->buffer[k] = rightArr[j];
            j++;
        }
        k++;
    }

    // Masukkan sisanya
    while (i < leftSub){
        dataPengobatan->buffer[k] = leftArr[i];
        i++;
        k++;
    }

    while (j < rightSub){
        dataPengobatan->buffer[k] = rightArr[j];
        j++;
        k++;
    }

    // Free biar ga memmory leak;
    free(leftArr);
    free(rightArr);
}

void mergeSortPengobatanByID(ListPengobatan* dataPengobatan, int left, int right){
    // Recursive
    if (left < right){
        int mid = (left + right) / 2;
        mergeSortPengobatanByID(dataPengobatan, left, mid); // kiri
        mergeSortPengobatanByID(dataPengobatan, mid + 1, right); // kanan
        mergePengobatanByID(dataPengobatan, left, mid, right);
    }
}

int binarySearchPengobatanByID(pengobatan* dataPengobatan, int left, int right, int target){
    while (left <= right){
        int mid = (left + right) / 2;
        if (dataPengobatan[mid].idPemilik == target){
            return mid; // Found
        } else if (dataPengobatan[mid].idPemilik > target){
            right = mid - 1; // Cari di sebelah kiri
        } else {
            left = mid + 1; // Cari di sebelah kanan
        }
    }
    return UNEXISTS;
}

void freeListPengobatan(ListPengobatan* dataPengobatan){
    if (dataPengobatan == NULL){
        return;
    }

    for (int i = 0; i < dataPengobatan->jumlahPemilikObat; i++){
        // free stack
        freeStackPerut(&dataPengobatan->buffer[i].obatDiminum);
        // Free aturanMinumObat array
        if (dataPengobatan->buffer[i].aturanMinumObat != NULL) {
            free(dataPengobatan->buffer[i].aturanMinumObat);
            dataPengobatan->buffer[i].aturanMinumObat = NULL;
        }

        // Free inventory.idObat array
        if (dataPengobatan->buffer[i].obatDimiliki.idObat != NULL) {
            free(dataPengobatan->buffer[i].obatDimiliki.idObat);
            dataPengobatan->buffer[i].obatDimiliki.idObat = NULL;
        }
        // free aturanminum
        // free idPemilik
    }
    // Free buffer of pengobatan structs
    if (dataPengobatan->buffer != NULL) {
        free(dataPengobatan->buffer);
        dataPengobatan->buffer = NULL;
    }

    // Reset counters
    dataPengobatan->jumlahPemilikObat = 0;
    dataPengobatan->kapasitas = 0;


}