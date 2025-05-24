#include <stdio.h>
#include <stdlib.h>
#include "MAIN_pengobatan.h"
void diagnosis(int idDokter, ListUser* dataUser, ListPenyakit dataPenyakit, HashMapDokterQueue* mapDokQue, ListPengobatan* dataPengobatan){
    /* Diasumsikan yg masuk ni udh pasti cm dokter aja*/
    /* cuma periksa yg msh di queue, cek apakah yg dlm ruangan kosong atau ga*/
    ListDinamik* dalamRuangan = getHashMapDokterKeQueueDalamRuangan(mapDokQue, idDokter);

    if (isFullListDinamik(*dalamRuangan)){
        printf("Ruangan kamu masih penuh! Silahkan urus pasien kamu sampai sembuh dulu\n");
        return;
    }

    // Ambil queue yg dimiliki dokter terkait
    queuePasien* antrean = getHashMapDokterKeQueue(mapDokQue, idDokter);

    if (queue_isEmpty(*antrean)){
        printf("Tidak ada pasien untuk diperiksa\n");
        return;
    }

    // skrg bs proses 1 aja dulu
    int idPasien, indeksPasien, indeksPenyakit;
    dequeue(antrean, &idPasien);
    indeksPasien = binarySearchID(dataUser->buffer, 0, dataUser->nEff - 1, idPasien);
    indeksPenyakit = cariPenyakitDiDerita(dataUser->buffer[indeksPasien], dataPenyakit);
    if (indeksPenyakit == -1){ // ga sakit, kasih "sehat sj"
        setString(&dataUser->buffer[indeksPasien].riwayat_penyakit, "sehat");
        printf("%s tidak terdiagnosa penyakit apapun!\n", dataUser->buffer[indeksPasien].username.data);
    } else {
        setString(&dataUser->buffer[indeksPasien].riwayat_penyakit, dataPenyakit.buffer[indeksPenyakit].nama_penyakit.data);
        printf("%s terdiagnosa penyakit %s\n", dataUser->buffer[indeksPasien].username.data, 
            dataPenyakit.buffer[indeksPenyakit].nama_penyakit.data);
        // yang terdiagnosa dimasukkan ke list sj
        insertNewPemilikObat(dataPengobatan, idPasien);
    }
    // masukkan ke dalam ruangan
    insertListDinamik(dalamRuangan, idPasien);
}


void ngobatin(int idDokter, ListUser dataUser, ListMapPenyakitObat mapPenyakitObat, ListObat dataObat, ListPengobatan* dataPengobatan, HashMapDokterQueue* map, ListPenyakit dataPenyakit){
    // ambil ruangan dokter terkait dulu
    mergeSortID(&dataUser, 0, dataUser.nEff - 1, TRUE);
    mergeSortStringPenyakit(&dataPenyakit, 0, dataPenyakit.nEff - 1);
    ListDinamik* dalamRuangan = getHashMapDokterKeQueueDalamRuangan(map, idDokter);

    // cuma kasih obat ke yg blm punya obat sj atau ga yang obatnya salah/kurang diganti sj
    if (dalamRuangan->nEff == 0){
        printf("Tidak ada pasien yang dapat diobati, silahkan diagnosis pasien yang ada di antrean kamu dulu\n");

    }
    for (int i = 0; i < dalamRuangan->capacity - 1; i++){
        if (dalamRuangan->buffer[i] != UNEXISTS){
            // cari dulu nama penyakit si pasien
            int indeksDataUserPasien = binarySearchID(dataUser.buffer, 0, dataUser.nEff - 1, dalamRuangan->buffer[i]);
            
            // cari id penyakit
            int indeksDataPenyakit = binarySearchStringPenyakit(dataPenyakit.buffer, 0, dataPenyakit.nEff - 1, dataUser.buffer[indeksDataUserPasien].riwayat_penyakit);
            int idPenyakit = dataPenyakit.buffer[indeksDataPenyakit].id;

            // cari di map dulu
            int indeksDiMapPenyakitObat = binarySearchPenyakitID(&mapPenyakitObat, 0, mapPenyakitObat.nEff - 1, idPenyakit);

            // cari data pengobatannya di ListPengobatan
            int indeksPengobatanPasien = cariIndeksPemilikPengobatan(*dataPengobatan, dalamRuangan->buffer[i]);

            // kalau jumlah obatnya ga lengkap baru ksh lagi
            if (dataPengobatan->buffer[indeksPengobatanPasien].obatDimiliki.jumlahObat + 
                stackPerutLength(dataPengobatan->buffer[indeksPengobatanPasien].obatDiminum) <
                mapPenyakitObat.buffer[indeksDiMapPenyakitObat].jumlahObat){
                printf("Dokter sedang mengobati pasien\n");
                printf("Pasien memiliki penyakit %s\n", dataUser.buffer[indeksDataUserPasien].riwayat_penyakit.data);
                printf("Obat yang harus diberikan: \n");
                dataPengobatan->buffer[indeksPengobatanPasien].aturanMinumObat = malloc (sizeof(int) * mapPenyakitObat.buffer[indeksDiMapPenyakitObat].jumlahObat);
                int nomor = 1;
                for (int i = 0; i < mapPenyakitObat.buffer[indeksDiMapPenyakitObat].jumlahObat; i++){
                    int indeksDiDataObat = binarySearchObatByID(&dataObat, 0, dataObat.nEff - 1, mapPenyakitObat.buffer[indeksDiMapPenyakitObat].obatID[i]);
                    dataPengobatan->buffer[indeksPengobatanPasien].aturanMinumObat[i] = mapPenyakitObat.buffer[indeksDiMapPenyakitObat].obatID[i];
                    printf("%i. %s\n", nomor, dataObat.buffer[indeksDiDataObat].nama_obat.data);
                    nomor++;
                }
            }
        }
    }
}

void aku_boleh_pulang_ga_dok(Denah rumahSakit,ListUser* dataUser, int idPasien, ListPengobatan dataPengobatan, HashMapDokterQueue* mapDokQue){
    // cek apakah sdh terima diagnosis atau blm
    int indeksPasien = binarySearchID(dataUser->buffer, 0, dataUser->nEff -1, idPasien);
    if (dataUser->buffer[indeksPasien].riwayat_penyakit.data == NULL){
        printf("Kamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    } else if (strcmp(dataUser->buffer[indeksPasien].riwayat_penyakit.data, "sehat")){
        printf("Dokter sedang memeriksa keadaanmu . . .\n");
        printf("Selamat! kamu sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");
    }

    // cari indeksnya di dataPengobatan dl
    int indeksPemilik = cariIndeksPemilikPengobatan(dataPengobatan, idPasien);
    if (indeksPemilik == UNEXISTS){
        printf("Kamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    }

    // cek minum obatnya bener atau ga
    if (!(validateUrutanMinumObat(dataPengobatan.buffer[indeksPemilik]))){
        return;
    }

    // minumnya bener artinya bs pulang
    printf("Selamat kamu sudah sembuh!! sehat-sehat ya\n");
    setUserSehat(&dataUser->buffer[indeksPasien],dataUser->buffer[indeksPasien]);

    // cari ruangan pasien terkait
    keluarinPasienDariRuangan(rumahSakit, mapDokQue, idPasien);

}