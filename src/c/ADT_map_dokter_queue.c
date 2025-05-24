#include <stdio.h>
#include <stdlib.h>
#include "ADT_map_dokter_queue.h"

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

boolean insertHashMapDokterKeQueueDalamRuangan(HashMapDokterQueue* map, int idDokter, ListDinamik pasienDalamRuangan){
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
    map->buffer[indeks].dalamRuangan = pasienDalamRuangan;
    map->buffer[indeks].isOccupied = TRUE;
    return TRUE;
}

queuePasien* getHashMapDokterKeQueue(HashMapDokterQueue* map, int idDokter){
    // cari dmn dl indeksnya
    int indeks = hashDokterKeQueue(map->capacity, idDokter);
    int start = indeks;

    while (map->buffer[indeks].isOccupied)
    {
        if(map->buffer[indeks].idDokter == idDokter){//cari sampe ketemu valuenya
            return &(map->buffer[indeks].antrean);
        }
        indeks = (indeks + 1) % map->capacity;

        if (indeks == start){
            break;
        }
    }
    return NULL; // case ga ketemu
    
}

ListDinamik* getHashMapDokterKeQueueDalamRuangan(HashMapDokterQueue* map, int idDokter){
    // cari dmn dl indeksnya
    int indeks = hashDokterKeQueue(map->capacity, idDokter);
    int start = indeks;

    while (map->buffer[indeks].isOccupied)
    {
        if(map->buffer[indeks].idDokter == idDokter){//cari sampe ketemu valuenya
            return &(map->buffer[indeks].dalamRuangan);
        }
        indeks = (indeks + 1) % map->capacity;

        if (indeks == start){
            break;
        }
    }
    return NULL; // case ga ketemu
    
}


void createHashMapDokterKeQueue(HashMapDokterQueue* map, int kapasitas){
    map->capacity = kapasitas;
    map->nEff = 0;
    map->buffer = malloc (sizeof(DokterQueueMap) * map->capacity);
    if(map->buffer == NULL){
        map->capacity = 0;
        return;
    }

    // inisiasi value" tertentu
    for (int i = 0; i < map->capacity; i++){
        map->buffer[i].isOccupied = FALSE;
        map->buffer[i].antrean.addrHead = NULL;
        map->buffer[i].antrean.addrTail = NULL;
        map->buffer[i].antrean.kapasitas = kapasitas;
        map->buffer[i].idDokter = UNEXISTS;
        createListDinamik(&map->buffer[i].dalamRuangan, 0);
    }
}

void freeHashMapDokterKeQueue(HashMapDokterQueue* map){
    free(map->buffer);
    map->buffer = NULL;
    map->capacity = 0;
    map->nEff = 0;
}

void keluarinPasienDariRuangan(Denah rumahSakit, HashMapDokterQueue* mapDokQue, int idPasien){
    for(int i = 0; i < rumahSakit.baris; i++){
        for (int j = 0; j <rumahSakit.kolom; j++){
            // cari di dlm ruangan aja
            ListDinamik* dalamRuangan = getHashMapDokterKeQueueDalamRuangan(mapDokQue, rumahSakit.dokterID[i][j]);
            for (int k = 0; k < dalamRuangan->capacity; k++){
                if (dalamRuangan->buffer[i] == idPasien){
                    dalamRuangan->buffer[i] = UNEXISTS;
                    return;
                }
            }
        }
    }
}