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