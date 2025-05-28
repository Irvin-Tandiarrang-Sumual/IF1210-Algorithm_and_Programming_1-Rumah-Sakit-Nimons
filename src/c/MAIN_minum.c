#include <stdlib.h>
#include <stdio.h>
#include "MAIN_minum.h"

void minum_obat(ListPengobatan* dataPengobatan, int idPasien, ListObat* dataObat){
    int indeksPemilik = cariIndeksPemilikPengobatan(*dataPengobatan, idPasien);
    if (indeksPemilik == UNEXISTS){
        printf("Pasien tidak terdaftar di data pengobatan!\n");
        return;
    }

    // printf("Banyak obat: %i\n", dataPengobatan->buffer[indeksPemilik].inventory.nEff);
    // for (int i = 0; i < dataPengobatan->buffer[indeksPemilik].inventory.capacity; i++){
    //     printf("ID: %i\n", dataPengobatan->buffer[indeksPemilik].inventory.buffer[i]);
    // }

    // cek inventory
    if (dataPengobatan->buffer[indeksPemilik].inventory.nEff == 0){
        printf("Tidak terdapat obat di inventory\n");
        return;
    }

    // tampilkan obat yang ada di inventory
    tampilkanDaftarObat(dataPengobatan, indeksPemilik, dataObat);

    printf("\n>>> Pilih obat untuk diminum: ");
    int pilihan;
    scanf("%i", &pilihan);
    if (pilihan < 1 || pilihan > dataPengobatan->buffer[indeksPemilik].inventory.nEff){
        printf("\nPilihan nomor tidak tersedia!\n");
        return;
    }

    int idObatDiHapus = deleteElmtListDinamik(&dataPengobatan->buffer[indeksPemilik].inventory, pilihan - 1);

    // masukkan ke stack perut
    pushObat(&dataPengobatan->buffer[indeksPemilik].obatDiminum, idObatDiHapus);
    
    int idxNama = binarySearchObatByID(dataObat, 0, dataObat->nEff - 1, idObatDiHapus);
    if (idxNama != UNEXISTS) {
        stripNewLine(dataObat->buffer[idxNama].nama_obat.data);
        printf("GLEKGLEKGLEK... %s berhasil diminum!!!\n", dataObat->buffer[idxNama].nama_obat.data);
    } else {
        printf("GLEKGLEKGLEK... Obat ID=%d berhasil diminum!!!\n", idObatDiHapus);
    }
}

void minum_penawar(ListPengobatan* dataPengobatan, int idPemilik, ListObat* dataObat){
    // cari indeks di list pengobatan
    
    int indeksPemilik = cariIndeksPemilikPengobatan(*dataPengobatan, idPemilik);
    if (indeksPemilik == UNEXISTS){
        printf("Pasien tidak terdaftar di data pengobatan!\n");
        return;
    }
    if (stackPerutIsEmpty(dataPengobatan->buffer[indeksPemilik].obatDiminum)){
        printf("Perut kosong!! Belum ada obat yang dimakan\n");
        return;
    }
    
    // Lanjut minum penawar
    int idObatDikeluarkan = popObat(&dataPengobatan->buffer[indeksPemilik].obatDiminum);
    if (idObatDikeluarkan == UNEXISTS){
        printf("Gagal mengeluarkan obat\n");
        return;
    }

    // Masukkan ke inventory
    insertListDinamik(&dataPengobatan->buffer[indeksPemilik].inventory, idObatDikeluarkan);

    // bug testing
    // printf("Isi perut saat ini (dari bawah ke atas):\n");
    // for (int i = 0; i <= stackPerutLength(dataPengobatan->buffer[indeksPemilik].obatDiminum); i++) {
    //     printf(" - ID Obat: %d\n", dataPengobatan->buffer[indeksPemilik].obatDiminum.idObat[i]);
    // }

    // berhasil dikeluarkan
    int indeksObat = binarySearchObatByID(dataObat, 0, dataObat->nEff - 1, idObatDikeluarkan);
    if (indeksObat != UNEXISTS) {
        stripNewLine(dataObat->buffer[indeksObat].nama_obat.data);
        printf("Uwekkk!!! %s keluar dan kembali ke inventory\n", dataObat->buffer[indeksObat].nama_obat.data);
    } else {
        printf("Uwekkk!!! Obat dengan ID = %i keluar dan kembali ke inventory\n", idObatDikeluarkan);
    }
}