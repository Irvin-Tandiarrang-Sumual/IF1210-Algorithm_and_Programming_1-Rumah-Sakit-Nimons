#include <stdio.h>
#include <stdlib.h>
#include "ADT_map_penyakit_handler.h"

int hashPenyakit(int kapasitas, int penyakitID){
    return (penyakitID % kapasitas);
}

void createHashMapPenyakitObat(HashMapPenyakitObat* map, int kapasitas){
    map->capacity = kapasitas;
    map->nEff = 0;
    map->buffer = malloc(sizeof(PenyakitObatMap) * map->capacity);

    if (map->buffer == NULL){
        map->capacity = 0;
        return;
    }

    for (int i = 0; i < map->capacity; i++){
        map->buffer[i].isOccupied = FALSE;
        map->buffer[i].penyakitID = UNEXISTS;
        createListDinamik(&map->buffer[i].obatID, 0);
    }
}

boolean insertHashMapPenyakitObat(HashMapPenyakitObat* map, int penyakitID, ListDinamik obatList){
    if (map->nEff == map->capacity){
        expandHashMapPenyakitObat(map);
    }

    int indeks = hashPenyakit(map->capacity, penyakitID);

    while (map->buffer[indeks].isOccupied && map->buffer[indeks].penyakitID != penyakitID){
        indeks = (indeks + 1) % map->capacity;
    }

    if (!map->buffer[indeks].isOccupied){
        map->nEff++;
    } else {
        dealokasiListDinamik(&map->buffer[indeks].obatID);
    }

    map->buffer[indeks].penyakitID = penyakitID;
    createListDinamik(&map->buffer[indeks].obatID, obatList.capacity);
    map->buffer[indeks].obatID.nEff = obatList.nEff;
    
    for (int i = 0; i < obatList.nEff; i++){
        map->buffer[indeks].obatID.buffer[i] = obatList.buffer[i];
    }

    map->buffer[indeks].isOccupied = TRUE;
    return TRUE;
}


ListDinamik* getHashMapPenyakitObat(HashMapPenyakitObat* map, int penyakitID){
    int indeks = hashPenyakit(map->capacity, penyakitID);
    int start = indeks;

    while (map->buffer[indeks].isOccupied){
        if (map->buffer[indeks].penyakitID == penyakitID){
            return &(map->buffer[indeks].obatID);
        }

        indeks = (indeks + 1) % map->capacity;
        if (indeks == start){
            break;
        }
    }

    return NULL;
}

void freeHashMapPenyakitObat(HashMapPenyakitObat* map){
    for (int i = 0; i < map->capacity; i++){
        if (map->buffer[i].isOccupied){
            dealokasiListDinamik(&map->buffer[i].obatID);
        }
    }

    free(map->buffer);
    map->buffer = NULL;
    map->capacity = 0;
    map->nEff = 0;
}

void expandHashMapPenyakitObat(HashMapPenyakitObat* map){
    int oldCapacity = map->capacity;
    PenyakitObatMap* oldBuffer = map->buffer;

    int newCapacity = oldCapacity * 2;
    createHashMapPenyakitObat(map, newCapacity); // reinit with new capacity

    for (int i = 0; i < oldCapacity; i++){
        if (oldBuffer[i].isOccupied){
            insertHashMapPenyakitObat(map, oldBuffer[i].penyakitID, oldBuffer[i].obatID);
            dealokasiListDinamik(&oldBuffer[i].obatID); // prevent memory leak
        }
    }

    free(oldBuffer);
}

boolean addObatToPenyakitDenganUrutan(HashMapPenyakitObat* map, int penyakitID, int obatID, int order){
    ListDinamik* obatList = getHashMapPenyakitObat(map, penyakitID);

    if (obatList == NULL){
        ListDinamik newList;
        createListDinamik(&newList, order);
        setElmtListDinamik(&newList, order - 1, obatID);
        insertHashMapPenyakitObat(map, penyakitID, newList);
        dealokasiListDinamik(&newList);
    } else {
        setElmtListDinamik(obatList, order - 1, obatID);
    }

    return TRUE;
}

void printHashMapPenyakitObat(HashMapPenyakitObat* maps) {
    printf("=== Daftar Mapping Penyakit-Obat ===\n");
    printf("Capacity: %d, nEff: %d\n\n", maps->capacity, maps->nEff);

    for (int i = 0; i < maps->capacity; i++) {
        if (maps->buffer[i].isOccupied) {
            printf("Penyakit ID: %d\n", maps->buffer[i].penyakitID);
            printf("Jumlah Obat: %d\n", maps->buffer[i].obatID.nEff);
            printf("Daftar Obat ID (Urutan Minum): ");

            for (int j = 0; j < maps->buffer[i].obatID.nEff; j++) {
                printf("%d", maps->buffer[i].obatID.buffer[j]);
                if (j < maps->buffer[i].obatID.nEff - 1) {
                    printf(", ");
                }
            }
            printf("\n\n");
        }
    }
    printf("===================================\n");
}
