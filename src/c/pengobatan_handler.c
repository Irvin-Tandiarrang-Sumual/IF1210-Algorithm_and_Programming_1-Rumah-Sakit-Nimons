#include <stdio.h>
#include <stdlib.h>
#include "pengobatan_handler.h"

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

void tampilkanInventory(const inventory *inv) {
    printf("============ DAFTAR OBAT ============\n");
    for (int i = 0; i < inv->jumlahObat; i++) {
        printf("%2d. Obat ID=%d\n", i + 1, inv->idObat[i]);
    }
}

int hapusInventory(inventory *inv, int pilihan) {
    if (pilihan < 1 || pilihan > inv->jumlahObat) {
        return -1;
    }
    int idx = pilihan - 1;
    int id = inv->idObat[idx];
    for (int j = idx; j < inv->jumlahObat - 1; j++) {
        inv->idObat[j] = inv->idObat[j + 1];
    }
    inv->jumlahObat--;
    return id;
}

