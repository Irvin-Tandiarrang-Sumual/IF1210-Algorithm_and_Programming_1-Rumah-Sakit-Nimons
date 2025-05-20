#include <stdio.h>
#include <stdlib.h>
#include "map_penyakit_handler.h"

void insertObatID(PenyakitObatMap* map, int idObat, int urutanMinum){
    // Kalo penuh, alokasikan ulang
    if (map->jumlahObat == map->kapasitasObat){
        map->kapasitasObat += 4;
        map->obatID = realloc(map->obatID, map->kapasitasObat * sizeof(int));
    }
    map->obatID[urutanMinum - 1] = idObat;
    map->jumlahObat++;
}