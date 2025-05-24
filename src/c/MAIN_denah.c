#include <stdio.h>
#include <stdlib.h>
#include "MAIN_denah.h"

void tampilkanDenah(Denah* denah){
    printf("\n");
    // Print header kolom
    printf("   ");
    for (int i = 1; i <= denah->kolom; i++) {
        printf("%3d  ", i);
    }
    printf("\n");

    // Print garis pembatas atas
    printf("  +");
    for (int i = 0; i < denah->kolom; i++) {
        printf("----+");
    }
    printf("\n");
    // Print isi denah
    for (int i = 0; i < denah->baris; i++) {
        // Label baris (A, B, C, ...)
        printf("%c |", 'A' + i);

        for (int j = 0; j < denah->kolom; j++) {
            printf(" %c%d |", 'A' + i, j + 1);

        }
        printf("\n");

        // Print garis pembatas bawah
        printf("  +");
        for (int j = 0; j < denah->kolom; j++) {
            printf("----+");
        }
        printf("\n");
    }
}

void tampilkanRuangan(Denah* denah, ListUser* dataUser, char* ruanganInput, HashMapDokterQueue map, boolean printLuar){
    // Parse input ruangan (format A1, B2, etc)
    char baris = ruanganInput[0];
    int kolom = atoi(ruanganInput + 1);

    // Validasi input
    if (baris < 'A' || baris > 'A' + denah->baris - 1 ||
        kolom < 1 || kolom > denah->kolom) {
        printf("Ruangan tidak valid!\n");
        return;
    }

    // Siapin ruangan yang mo ditampilin
    int barisIdx = baris - 'A';
    int kolomIdx = kolom - 1;
    int idRuanganDokterDiTampilkan = denah->dokterID[barisIdx][kolomIdx];

    printf("\n--- Detail Ruangan %s ---\n", ruanganInput);
    printf("Kapasitas : %d\n", denah->kapasitasDalam);

    // Cari data dokter
    if (idRuanganDokterDiTampilkan != 0) {
        int idxDokter = binarySearchID(dataUser->buffer, 0, dataUser->nEff - 1, idRuanganDokterDiTampilkan);
        if (idxDokter != UNEXISTS) {
            printf("Dokter : %s\n", dataUser->buffer[idxDokter].username.data);
        } else {
            printf("Dokter : -\n");
            printf(">> Pasien di antrean:\n");
            printf("   Tidak ada pasien dalam ruangan saat ini.\n");
            printf("----------------------------------\n");
            return;
        }
    } else {
        printf("Dokter : -\n");
        printf(">> Pasien di antrean:\n");
        printf("   Tidak ada pasien dalam ruangan saat ini.\n");
        printf("----------------------------------\n");
        return;
    }

    // Tampilkan pasien
    // cari di map
    queuePasien* pasien = getHashMapDokterKeQueue(&map, idRuanganDokterDiTampilkan);
    ListDinamik* dalamRuangan = getHashMapDokterKeQueueDalamRuangan(&map, idRuanganDokterDiTampilkan);

    // yg di dalam ruangan
    tampilkanPasienDalamRuangan(*dalamRuangan, *dataUser);

    // yg ngantre di luar
    printQueue(*pasien, dataUser); 
}

void assignDokter(Denah* rumahSakit, ListUser* DataUser, HashMapDokterQueue* mapDokQue){
    // Minta input username
    printf("Username: ");
    String usrname;
    getString(&usrname);

    // Minta input ruangan
    char ruang[16];
    printf("Ruangan: ");
    scanf("%15s", ruang);

    // Ubah ruangan ke ruangan
    char baris = ruang[0];
    int kolom = atoi(ruang + 1);

    // Cari id ruangan
    int barisIdx = baris - 'A';
    int kolomIdx = kolom - 1;

    if (barisIdx < 0 || barisIdx >= rumahSakit->baris || kolomIdx < 0 || kolomIdx >= rumahSakit->kolom) {
        printf("Ruangan %s tidak valid!\n", ruang);
        return;
    }

    // Cari id dokternya
    int idDokterInput = UNEXISTS; // Dokter yang baru mau di-assign
    for (int i = 0; i < DataUser->nEff; i++){
        if (compareInSensitive(usrname, DataUser->buffer[i].username) == 0){
            idDokterInput = DataUser->buffer[i].id;
            break;
        }
    }

    if (idDokterInput == UNEXISTS){
        printf("Tidak ada dokter yang bernama %s\n", usrname.data);
        return;
    }

    // Cek apakah dokternya sudah punya ruangan atau engga
    int ruanganTugasBaris = UNEXISTS;
    int ruanganTugasKolom = UNEXISTS;
    boolean found = FALSE;
    findRuanganDokter(idDokterInput, *rumahSakit, &ruanganTugasBaris, &ruanganTugasKolom);

    // convert ruangan tugas ke penulisan nama
    char kodeRuanganTugas[16];
    if (ruanganTugasBaris != UNEXISTS && ruanganTugasKolom != UNEXISTS){
        sprintf(kodeRuanganTugas, "%c%d", 'A' + ruanganTugasBaris, ruanganTugasKolom + 1);
    }

    int idDokterPendahulu =
        binarySearchID(DataUser->buffer, 0, DataUser->
        nEff - 1, rumahSakit->dokterID[barisIdx][kolomIdx]);

    // Kasus 1: Ruangan Kosong dan dokter belum di assign di ruang manapun
    if (rumahSakit->dokterID[barisIdx][kolomIdx] == UNEXISTS && ruanganTugasBaris == UNEXISTS && ruanganTugasKolom == UNEXISTS)
    {
        // masukkan dokternya ke hashMap
        queuePasien antrean;
        ListDinamik dalamRuangan;
        createQueue(&antrean);
        createListDinamik(&dalamRuangan, rumahSakit->kapasitasDalam);
        if (!(insertHashMapDokterKeQueue(mapDokQue, idDokterInput, antrean) 
                      && insertHashMapDokterKeQueueDalamRuangan(mapDokQue, idDokterInput, dalamRuangan))){
            printf("Gagal alokasi dokter");
            return;
        }
        rumahSakit->dokterID[barisIdx][kolomIdx] = idDokterInput;
        printf("Dokter %s berhasil diassign ke ruangan %s!\n", usrname.data, ruang);
    }
    // Kasus 2: Ruangan kosong tapi dokter sudah diassign di ruang lain
    else if (rumahSakit->dokterID[barisIdx][kolomIdx] == UNEXISTS && ruanganTugasBaris != UNEXISTS && ruanganTugasKolom != UNEXISTS)
    {
        printf("Dokter %s sudah di-assign ke ruangan %s!\n", usrname.data, kodeRuanganTugas);
    }
    // Kasus 3: Ruangan tidak kosong dan dokter belum di-assign
    else if (rumahSakit->dokterID[barisIdx][kolomIdx] != UNEXISTS && ruanganTugasBaris == UNEXISTS && ruanganTugasKolom == UNEXISTS){
        printf("Ruangan %s sudah ditempati oleh dokter %s!\n", ruang,
            DataUser->buffer[idDokterPendahulu].username.data);
        printf("Silakan cari ruangan lain untuk dokter %s.\n", usrname.data);
    }
    // Kasus 4: Ruangan tidak kosong dan dokter sudah diassign di ruang lain
    else // rumahSakit->ruangan[idxRuangan].dokterID != UNEXISTS && ruanganTugasBaris != UNEXISTS && ruanganTugasKolom != UNEXISTS)
    {
        printf("Dokter %s sudah menempati ruangan %s!\n", usrname.data, kodeRuanganTugas);
        printf("Ruangan %s juga sudah ditempati oleh dokter %s!\n",
            ruang, DataUser->buffer[idDokterPendahulu].username.data);
    }
}