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

/*
typedef struct {
    int* idObat;
    int top;
} stackPerut;

typedef struct {
    int* idObat;
    int jumlahObat;
    int kapasitas;
} inventory;

typedef struct {
    stackPerut obatDiminum;
    inventory  obatDimiliki;
    int* aturanMinumObat;
    int idPemilik;
} pengobatan;

typedef struct {
    int jumlahPemilikObat;
    pengobatan* buffer;
} ListPengobatan;
*/
void insertNewPemilikObat(ListPengobatan* dataPengobatan, int idPemilik){
    if (dataPengobatan->jumlahPemilikObat + 1 > dataPengobatan->kapasitas) {
        if (!(expandPengobatanBuffer(dataPengobatan))){
            printf("Gagal expand buffer pengobatan\n");
            return;
        }
    }
    dataPengobatan->buffer[dataPengobatan->jumlahPemilikObat].idPemilik = idPemilik;
    dataPengobatan->jumlahPemilikObat++;
}

boolean validateUrutanMinumObat(pengobatan milikPasien){
    int lenDiMinum = stackPerut_length(milikPasien.obatDiminum);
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