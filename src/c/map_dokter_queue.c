#include <stdio.h>
#include <stdlib.h>
#include "map_dokter_queue.h"

int hashDokterKeQueue(int kapasitas, int idDokter){
    return (idDokter % kapasitas);
}

boolean insertHashMapDokterKeQueue(HashMapDokterQueue* map, int idDokter, queuePasien antrean){
    // cek penuh atau ga
    if (map->nEff == map->capacity){
        return FALSE; // penuh
    }

    // hash dl buat cari idx
    int indeks = hashDokterKeQueue(map->capacity, idDokter);

    // pake linear probing buat ngisinya
    while (map->buffer[indeks].isOccupied && map->buffer[indeks].idDokter != idDokter)
    {
        indeks = (indeks + 1) % map->capacity;
    }

    // cek apakah element baru atau bkn
    if (!map->buffer[indeks].isOccupied){
        map->nEff++;
    }

    map->buffer[indeks].idDokter = idDokter;
    map->buffer[indeks].antrean = antrean;
    map->buffer[indeks].isOccupied = TRUE;
    return TRUE;
}

queuePasien* getHashMapDokterKeQueue(HashMapDokterQueue* map, int idDokter){
    int indeks = hashDokterKeQueue(map->capacity, idDokter);
    int start = indeks;

    while (map->buffer[indeks].isOccupied)
    {
        if(map->buffer[indeks].idDokter == idDokter){
            return map->buffer[indeks].antrean;
        }
    }
    
}
void createHashMapDokterKeQueue(HashMapDokterQueue* map, int kapasitas){
    map->capacity = kapasitas;
    map->nEff = 0;
    map->buffer = malloc (sizeof(DokterQueueMap) * map->capacity);
}

void freeHashMapDokterKeQueue(HashMapDokterQueue* map){
    free(map->buffer);
    map->buffer = NULL;
    map->capacity = 0;
    map->nEff = 0;
}