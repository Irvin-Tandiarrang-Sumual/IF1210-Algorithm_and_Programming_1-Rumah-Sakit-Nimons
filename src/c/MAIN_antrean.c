#include "MAIN_antrean.h"
#include <stdio.h>
#include <stdlib.h>

void lihat_antrean(Denah rumahSakit, ListUser dataUser, HashMapDokterQueue map)
{
    // Kasih lihat denah secara keseluruhan dulu
    tampilkanDenah(&rumahSakit);
    // tampilkan ruangan yang tidak kosong
    for (int i = 0; i < rumahSakit.baris; i++) {
        for (int j = 0; j < rumahSakit.kolom; j++) {
            if (rumahSakit.dokterID[i][j] != UNEXISTS) {
                char kode[16];
                snprintf(kode, sizeof(kode), "%c%d", 'A' + i, j + 1);
                tampilkanRuangan(&rumahSakit, &dataUser, kode, map, TRUE);
            }
        }
    }
}

void daftar_check_up(int idPasien, ListUser *dataUser, Denah rumahSakit, HashMapDokterQueue *mapDokQue)
{
    int *iDDokterAvailable = malloc(sizeof(int) * rumahSakit.baris * rumahSakit.kolom);
    char **kodeRuanganAvailable = malloc(sizeof(char *) * rumahSakit.baris * rumahSakit.kolom);
    // cek apakah sdh ada di antrean atau tidak
    for (int i = 0; i < rumahSakit.baris; i++) {
        for (int j = 0; j < rumahSakit.kolom; j++) {
            if (rumahSakit.dokterID[i][j] != UNEXISTS) {
                queuePasien *antrean = getHashMapDokterKeQueue(mapDokQue, rumahSakit.dokterID[i][j]);
                // cari ada di suatu antrean atau ga
                int terdaftar = urutanDiLuarRuangan(*antrean, idPasien);
                if (terdaftar != UNEXISTS || CekDataUserTidakLengkap(dataUser->buffer[idPasien]) == 0) {
                if (terdaftar != UNEXISTS ) {
                    // artinya udh ada di antrean
                    printf("Anda sudah terdaftar dalam antrean check-up\n");
                    printf("Silahkan selesaikan check-up yang sudah terdaftar terlebih dahulu\n");
                    free(kodeRuanganAvailable);
                    free(iDDokterAvailable);
                    return;
                }
            }
        }
    }
    // belum terdaftar
    int indeksDiDataUser = binarySearchID(dataUser->buffer, 0, dataUser->nEff - 1, idPasien);
    printf("Berikut adalah daftar check up yang kamu harus isi: \n");
    printf("\n===================Daftar Check UP=====================\n");
    inputDataMedis(&dataUser->buffer[indeksDiDataUser]);

    // pilih dokter
    printf("Berikut adalah daftar dokter yang tersedia: \n");
    int nomor = 1;
    for (int i = 0; i < rumahSakit.baris; i++) {
        for (int j = 0; j < rumahSakit.kolom; j++) {
            if (rumahSakit.dokterID[i][j] != UNEXISTS) {
                indeksDiDataUser = binarySearchID(dataUser->buffer, 0, dataUser->nEff - 1, rumahSakit.dokterID[i][j]);
                queuePasien *antrean = getHashMapDokterKeQueue(mapDokQue, rumahSakit.dokterID[i][j]);
                if (!(queue_isFull(*antrean))) {
                    iDDokterAvailable[nomor - 1] = rumahSakit.dokterID[i][j];
                    char kodeRuangan[16];
                    snprintf(kodeRuangan, sizeof(kodeRuangan), "%c%d", i + 'A', j + 1);
                    kodeRuanganAvailable[nomor - 1] = malloc(strlen(kodeRuangan) + 1);
                    strcpy(kodeRuanganAvailable[nomor - 1], kodeRuangan);
                    printf("%i. Dr. %s - Spesialisasi Umum - Ruangan %s\n", nomor, dataUser->buffer[indeksDiDataUser].username.data, kodeRuangan);
                    nomor++;
                }
            }
        }
    }
    if (nomor == 1) {
        printf("Maaf ternyata tidak ada antrean yang tidak penuh.\n");
        printf("Silahkan menunggu\n");
        // free memori
        for (int i = 0; i < nomor - 1; i++) {
            free(kodeRuanganAvailable[i]);
        }
        free(kodeRuanganAvailable);
        free(iDDokterAvailable);
        return;
    }
    else if (nomor == 2) {
        printf("Hanya tersedia pilihan dokter %i: ", nomor - 1);
    }
    else {
        printf("Pilih dokter: (%i - %i): ", 1, nomor - 1);
    }

    int pilihanDokter;
    do {
        scanf("%i", &pilihanDokter);
    } while (!(pilihanDokter >= 1 && pilihanDokter <= nomor - 1));

    indeksDiDataUser = binarySearchID(dataUser->buffer, 0, dataUser->nEff - 1, iDDokterAvailable[pilihanDokter - 1]);
    queuePasien *antreanDiMasuki = getHashMapDokterKeQueue(mapDokQue, iDDokterAvailable[pilihanDokter - 1]);
    enqueue(antreanDiMasuki, idPasien);

    printf("Pendaftaran check-up berhasil!!\n");
    printf("Anda terdaftar di antrean Dr. %s di ruangan %s.\n", dataUser->buffer[indeksDiDataUser].username.data, kodeRuanganAvailable[pilihanDokter - 1]);
    printf("Posisi antrean Anda: %i\n", queue_length(*antreanDiMasuki));

    // free memori
    for (int i = 0; i < nomor - 1; i++) {
        free(kodeRuanganAvailable[i]);
    }
    free(kodeRuanganAvailable);
    free(iDDokterAvailable);
}

void antrean_saya(int idPasien, Denah rumahSakit, HashMapDokterQueue map, ListUser dataUser)
{
    // MERGE SORT BASED ON ID GA MERUBAH DI LUAR
    mergeSortID(&dataUser, 0, dataUser.nEff - 1, TRUE);
    for (int i = 0; i < rumahSakit.baris; i++) {
        for (int j = 0; j < rumahSakit.kolom; j++) {
            // cari di ruangan yg ada dokternya
            int idDokter = rumahSakit.dokterID[i][j];
            if (idDokter != UNEXISTS) {
                queuePasien *antrean = getHashMapDokterKeQueue(&map, idDokter);
                int urutan = urutanDiLuarRuangan(*antrean, idPasien);
                // proses kalo urutan valid sj
                if (urutan != UNEXISTS) { // di antrean
                    // cari indeks dokter di dalam dataUser
                    if (urutan == 0){
                        printf("Anda sedang berada di dalam ruangan dokter\n");
                        return;
                    }

                    // case kalo ga di ruangan
                    int indeksDokter = binarySearchID(dataUser.buffer, 0, dataUser.nEff - 1, idDokter);
                    char kodeRuangan[16];
                    sprintf(kodeRuangan, "%c%d", 'A' + i, j + 1);
                    printf("Status antrean Anda: \n");
                    printf("Dokter: %s\n", dataUser.buffer[indeksDokter].username.data);
                    printf("Ruangan: %s\n", kodeRuangan);
                    printf("Posisi Antrean: %i dari %i\n", urutan, queue_length(*antrean) - antrean->kapasitasRuangan);
                    return;
                }
            }
        }
    }
    // default kalo blm ada
    printf("Anda belum terdaftar dalam antrean check-up!\n");
    printf("Silakan daftar terlebih dahulu dengan command DAFTAR_CHECKUP.\n");
}