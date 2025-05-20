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