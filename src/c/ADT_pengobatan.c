#include <stdio.h>
#include <stdlib.h>
#include "ADT_pengobatan.h"

void createListPengobatan(ListPengobatan* dataPengobatan, int capacity) {
    dataPengobatan->kapasitas = capacity;
    dataPengobatan->jumlahPemilikObat = 0;
    dataPengobatan->buffer = malloc(capacity * sizeof(pengobatan));

    for (int i = 0; i < capacity; i++) {
        dataPengobatan->buffer[i].idPemilik = UNEXISTS;
        dataPengobatan->buffer[i].idPenyakit = UNEXISTS;
        createStackPerut(&dataPengobatan->buffer[i].obatDiminum, 1);
        createListDinamik(&dataPengobatan->buffer[i].inventory, 1);
    }
}
boolean expandPengobatanBuffer(ListPengobatan* dataPengobatan) {
    int oldCapacity = dataPengobatan->kapasitas;
    int newCapacity = oldCapacity * 2;
    pengobatan* temp = realloc(dataPengobatan->buffer, newCapacity * sizeof(pengobatan));

    if (temp == NULL) {
        return FALSE; // gagal expand
    }

    dataPengobatan->buffer = temp;

    // Inisialisasi elemen baru yang ditambahkan
    for (int i = oldCapacity; i < newCapacity; i++) {
        dataPengobatan->buffer[i].idPemilik = UNEXISTS;
        dataPengobatan->buffer[i].idPenyakit = UNEXISTS;
        createStackPerut(&dataPengobatan->buffer[i].obatDiminum, 1);
        createListDinamik(&dataPengobatan->buffer[i].inventory, 1);
    }

    dataPengobatan->kapasitas = newCapacity;
    return TRUE;
}

void insertNewPemilikObat(ListPengobatan* dataPengobatan, int idPemilik) {
    // Expand dulu jika full (tidak ada slot UNEXISTS)
    if (dataPengobatan->jumlahPemilikObat >= dataPengobatan->kapasitas) {
        if (!expandPengobatanBuffer(dataPengobatan)) {
            printf("Gagal expand buffer pengobatan\n");
            return;
        }
    }

    // Langsung cari slot kosong dan insert
    for (int i = 0; i < dataPengobatan->kapasitas; i++) {
        if (dataPengobatan->buffer[i].idPemilik == UNEXISTS) {
            dataPengobatan->buffer[i].idPemilik = idPemilik;
            dataPengobatan->buffer[i].idPenyakit = UNEXISTS;
            dataPengobatan->jumlahPemilikObat++;
            return;
        }
    }
}


boolean validateUrutanMinumObat(pengobatan milikPasien, HashMapPenyakitObat* mapPO, ListObat dataObat){
    int lenDiminum = stackPerutLength(milikPasien.obatDiminum);

    ListDinamik* obatSesuaiAturan = getHashMapPenyakitObat(mapPO, milikPasien.idPenyakit);

    if (obatSesuaiAturan == NULL){
        printf("Data obat untuk penyakit dengan ID %d tidak ditemukan di hash map!\n", milikPasien.idPenyakit);
        return FALSE;
    }
    if (lenDiminum != obatSesuaiAturan->nEff){
        printf("Masih ada obat yang belum kamu habiskan! Minum semuanya dulu yuk!\n");
        return FALSE; // beda
    }

    // cek ada yang salah atau ga
    int urutanMinumBenar = TRUE;
    for (int i = 0; i < lenDiminum; i++){
        int obatDiminum = milikPasien.obatDiminum.idObat[lenDiminum-  1- i];
        int obatSeharusnya = obatSesuaiAturan->buffer[i];

        if (obatDiminum != obatSeharusnya) {
            urutanMinumBenar = FALSE;
        }
    }
/*
Urutan peminuman obat yang diharapkan:
Paracetamol -> Oralit -> Paracetamol -> Aspirin

Urutan obat yang kamu minum
Paracetamol -> Oralit -> Aspirin -> Paracetamol

*/

    if (urutanMinumBenar == FALSE){
        printf("Maaf, tapi kamu masih belum bisa pulang!\n");
        printf("Terdapat kesalahan urutan saat kamu meminum obat\n");
        // print yg bener
        int nomorBenar = 1;
        printf("Urutan minum obat yang benar:\n");
        for (int i = 0; i < obatSesuaiAturan->capacity; i++){
            int idObat = obatSesuaiAturan->buffer[i];
            if (idObat != UNEXISTS){
                int indeksDObat = binarySearchObatByID(&dataObat, 0, dataObat.nEff - 1, idObat);
                printf("    %i. %s\n", nomorBenar, dataObat.buffer[indeksDObat].nama_obat.data);
                nomorBenar++;
            }
        }

        // print si pasien minumnya gmn
        int nomorDiPasien = 1;
        printf("Urutan obat yang kamu minum:\n");
        for (int i = 0; i < lenDiminum; i++){
            int idObat = milikPasien.obatDiminum.idObat[i];
            if (idObat != UNEXISTS){
                int indeksDObat = binarySearchObatByID(&dataObat, 0, dataObat.nEff - 1, idObat);
                printf("    %i. %s\n", nomorDiPasien, dataObat.buffer[indeksDObat].nama_obat.data);
                nomorDiPasien++;
            }
        }
        printf("Silahkan meminta penawar pada dokter lain\n");
        return FALSE;
    }


    return TRUE;
}

int cariIndeksPemilikPengobatan(ListPengobatan dataPengobatan, int idPemilik){
    for (int i = 0; i < dataPengobatan.jumlahPemilikObat; i++){
        if (idPemilik == dataPengobatan.buffer[i].idPemilik){
            return i;
        }
    }
    return UNEXISTS;
}

void tampilkanDaftarObat(ListPengobatan *dataPengobatan, int indeksPemilik, ListObat *dataObat) {
    printf("============ DAFTAR OBAT ============\n");

    ListDinamik *inventory = &dataPengobatan->buffer[indeksPemilik].inventory;
    if (inventory->nEff == 0) {
        printf("Tidak ada obat dalam inventory.\n");
        return;
    }
    int nomor = 0;
    for (int i = 0; i < inventory->capacity; i++) {
        int idObat = inventory->buffer[i];
        if (idObat != UNEXISTS) {
            int indeksObat = binarySearchObatByID(dataObat, 0, dataObat->nEff - 1, idObat);
            if (indeksObat != UNEXISTS) {
                printf("%d. %s\n", nomor + 1, dataObat->buffer[indeksObat].nama_obat.data);
                nomor++;
            }
        }
    }
}


void freeListPengobatan(ListPengobatan* dataPengobatan) {
    if (dataPengobatan == NULL || dataPengobatan->buffer == NULL) {
        return;
    }

    for (int i = 0; i < dataPengobatan->kapasitas; i++) {
        freeStackPerut(&dataPengobatan->buffer[i].obatDiminum);
        dealokasiListDinamik(&dataPengobatan->buffer[i].inventory);
    }

    // Free buffer utama
    free(dataPengobatan->buffer);
    dataPengobatan->buffer = NULL;
    dataPengobatan->jumlahPemilikObat = 0;
    dataPengobatan->kapasitas = 0;
}

void deletePemilikObat(ListPengobatan* dataPengobatan, int idPemilik) {
    for (int i = 0; i < dataPengobatan->kapasitas; i++) {
        if (dataPengobatan->buffer[i].idPemilik == idPemilik) {
            // Bebaskan resource terkait
            freeStackPerut(&dataPengobatan->buffer[i].obatDiminum);
            dealokasiListDinamik(&dataPengobatan->buffer[i].inventory);

            // Re-inisialisasi supaya slot bisa dipakai lagi tanpa pointer error
            createStackPerut(&dataPengobatan->buffer[i].obatDiminum, 1);
            createListDinamik(&dataPengobatan->buffer[i].inventory, 1);

            // Tandai kosong
            dataPengobatan->buffer[i].idPemilik = UNEXISTS;
            dataPengobatan->buffer[i].idPenyakit = UNEXISTS;

            dataPengobatan->jumlahPemilikObat--;
            return;
        }
    }
    printf("Pemilik dengan ID %d tidak ditemukan.\n", idPemilik);
}

void fillIDPenyakit(ListPenyakit dataPenyakit, ListUser dataUser, ListPengobatan* dataPengobatan){
    for (int i = 0; i < dataPengobatan->jumlahPemilikObat; i++){
        int idUser = dataPengobatan->buffer[i].idPemilik;
        int indeksUser = binarySearchID(dataUser.buffer, 0, dataUser.nEff - 1, idUser);

        for (int j = 0; j < dataPenyakit.nEff; j++){
            if (strcmp(dataPenyakit.buffer[j].nama_penyakit.data,
                dataUser.buffer[indeksUser].riwayat_penyakit.data) == 0){
                // masukkan id
                dataPengobatan->buffer[i].idPenyakit = dataPenyakit.buffer[j].id;
                break;
            }
        }
    }
}