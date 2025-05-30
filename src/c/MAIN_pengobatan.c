#include <stdio.h>
#include <stdlib.h>
#include "MAIN_pengobatan.h"
void diagnosis(int idDokter, ListUser* dataUser, ListPenyakit dataPenyakit, 
    HashMapDokterQueue* mapDokQue, ListPengobatan* dataPengobatan){
    /* Diasumsikan yg masuk ni udh pasti cm dokter aja*/
    // cek si dokter udh ada punya ruangan atau blm
    if (!isDokterInHashMap(mapDokQue, idDokter)){
        printf("Dokter belum memiliki ruangan, silahkan assign dokter terlebih dahulu\n");
        return;
    }

    // Ambil queue yg dimiliki dokter terkait
    queuePasien* antrean = getHashMapDokterKeQueue(mapDokQue, idDokter);

    if (queue_isEmpty(*antrean)){
        printf("Tidak ada pasien untuk diperiksa\n");
        return;
    }

    // Asumsinya ada 1 yg lg di paling depan
    int currentID = antrean->addrHead->id;
    int indeksPasien = binarySearchID(dataUser->buffer, 0, dataUser->nEff - 1, currentID);

    // kalo udh di dalam dataPengobatan artinya udh pernah diperiksa
    for (int i = 0; i < dataPengobatan->kapasitas; i++){
        if (dataPengobatan->buffer[i].idPemilik == currentID){
            printf("%s sudah pernah didiagnosis\n", dataUser->buffer[indeksPasien].username.data);
            return;
        }
    }

    // skrg diagnosis penyakit
    int indeksPenyakit = cariPenyakitDiDerita(dataUser->buffer[indeksPasien], dataPenyakit);
    if (indeksPenyakit == UNEXISTS){ // ga sakit, kasih "sehat sj"
        printf("%s tidak terdiagnosa penyakit apapun!\n", dataUser->buffer[indeksPasien].username.data);
        dequeue(antrean, &currentID); // lgsg keluarin
        return;
    } else {
        setString(&dataUser->buffer[indeksPasien].riwayat_penyakit, dataPenyakit.buffer[indeksPenyakit].nama_penyakit.data);
        printf("%s terdiagnosa penyakit %s\n", dataUser->buffer[indeksPasien].username.data, 
            dataPenyakit.buffer[indeksPenyakit].nama_penyakit.data);
            
        // yang terdiagnosa dimasukkan ke list sj
        insertNewPemilikObat(dataPengobatan, currentID);
        int indeksDataPengobatan = cariIndeksPemilikPengobatan(*dataPengobatan, currentID);
        dataPengobatan->buffer[indeksDataPengobatan].idPenyakit = dataPenyakit.buffer[indeksPenyakit].id;
    }
}


void ngobatin(int idDokter, ListUser dataUser, HashMapPenyakitObat mapPenyakitObat, ListObat dataObat, ListPengobatan* dataPengobatan, HashMapDokterQueue* map, ListPenyakit dataPenyakit){
    // cek dokternya udh ada atau blm di hash
    if (!isDokterInHashMap(map, idDokter)){
        printf("Dokter belum memiliki ruangan, silahkan assign dokter terlebih dahulu\n");
        return;
    }    
    
    // ambil ruangan dokter terkait dulu
    queuePasien *antrean = getHashMapDokterKeQueue(map, idDokter);

    // cek kosong atau ga
    if (queue_isEmpty(*antrean)){
        printf("Tidak ada pasien yang dapat diobati\n");
        return;
    }

    int currentID = antrean->addrHead->id;
    int indeksUser = binarySearchID(dataUser.buffer, 0, dataUser.nEff - 1, currentID);

    printf("Dokter sedang mengobati pasien...\n");

    if (dataUser.buffer[indeksUser].riwayat_penyakit.data == NULL){
        printf("Pasien belum didiagnosis, silahkan diagnosis terlebih dahulu!\n");
        return;
    }

    // ni sisa kasih obat aja
    int indeksDataPengobatan = cariIndeksPemilikPengobatan(*dataPengobatan, currentID);
    // for(int i = 0; i < 1000; i++){
    //     printf("Result: %i\n", dataPengobatan->buffer[i].)
    // }
    ListDinamik* obatSuatuPenyakit = getHashMapPenyakitObat(&mapPenyakitObat, dataPengobatan->buffer[indeksDataPengobatan].idPenyakit);

    if (!stackPerutIsEmpty(dataPengobatan->buffer[indeksDataPengobatan].obatDiminum))
    {
        printf("Pasien telah diobati tolong cek pasien sudah meminum obat dengan benar!\n");
        return;
    }
    

    if (obatSuatuPenyakit == NULL){
        printf("Tidak ditemukan obat untuk penyakit tersebut.\n");
        return;
    }

    copyListDinamik(*obatSuatuPenyakit, &dataPengobatan->buffer[indeksDataPengobatan].inventory);

    // printout obatnya apa aja
    printf("Pasien memiliki penyakit %s\n", dataUser.buffer[indeksUser].riwayat_penyakit.data);
    printf("Obat yang harus diberikan:\n");
    int nomor = 1;
    for (int i = 0; i < obatSuatuPenyakit->nEff; i++){
        int indeksDiDataObat = binarySearchObatByID(&dataObat, 0, dataObat.nEff - 1, obatSuatuPenyakit->buffer[i]);
        printf("%i. %s\n", nomor, dataObat.buffer[indeksDiDataObat].nama_obat.data);
        nomor++;
    }
}

void aku_boleh_pulang_ga_dok(Denah rumahSakit,ListUser* dataUser, int idPasien, ListPengobatan* dataPengobatan, 
    HashMapDokterQueue* mapDokQue, HashMapPenyakitObat* mapPO, ListObat dataObat){
    // cek apakah sdh terima diagnosis atau blm
    int indeksPasien = binarySearchID(dataUser->buffer, 0, dataUser->nEff -1, idPasien);
    if (dataUser->buffer[indeksPasien].riwayat_penyakit.data == NULL){
        printf("Kamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    } 

    // cari indeksnya di dataPengobatan dl
    int indeksPemilik = cariIndeksPemilikPengobatan(*dataPengobatan, idPasien);
    if (indeksPemilik == UNEXISTS){
        printf("Kamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    }

    // cek minum obatnya bener atau ga
    if (!(validateUrutanMinumObat(dataPengobatan->buffer[indeksPemilik], mapPO, dataObat))){
        return;
    }

    // minumnya bener artinya bs pulang
    printf("Selamat kamu sudah sembuh!! sehat-sehat ya\n");
    setUserSehat(&dataUser->buffer[indeksPasien]);

    // mesti keluarin dari dataPengobatan
    deletePemilikObat(dataPengobatan, idPasien);

    // cari ruangan pasien terkait
    for (int i = 0; i < rumahSakit.baris; i++){
        for(int j = 0; j < rumahSakit.kolom; j++){
            if (rumahSakit.dokterID[i][j] != UNEXISTS){
                queuePasien* antrean = getHashMapDokterKeQueue(mapDokQue, rumahSakit.dokterID[i][j]);
                if (antrean->addrHead->id == idPasien){
                    dequeue(antrean, &idPasien);
                    return;
                }

            }
        }
    }
}