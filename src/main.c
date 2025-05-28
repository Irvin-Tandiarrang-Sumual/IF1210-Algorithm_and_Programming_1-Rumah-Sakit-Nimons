#include <stdio.h>
#include "header/rumah_sakit_nimons.h"

#include "string.h"


int main() {

    /*Keadaan awal code*/
    int status = 0;
    // user user1;
    ListUser listuser;
    Denah rumahSakit;
    ListPenyakit dataPenyakit;
    ListObat dataObat;
    ListPengobatan pengobatan;
    HashMapPenyakitObat dataObatPenyakit;
    HashMapDokterQueue hashMapDokQue;
    if (
        loadDataUser("src/file/datafile/user.csv", &listuser) 
        && loadObat("src/file/datafile/obat.csv", &dataObat) 
        && loadPenyakit("src/file/datafile/penyakit.csv", &dataPenyakit) 
        && loadObatPenyakit("src/file/datafile/obat_penyakit.csv", &dataObatPenyakit) 
        && loadFileConfig("src/file/datafile/config.txt", &rumahSakit, &pengobatan, &hashMapDokQue)
    ){
        // preparasi
        printf("File berhasil dibuka\n");
        mergeSortID(&listuser, 0, listuser.nEff - 1, TRUE);
        mergeSortPenyakitByID(&dataPenyakit, 0, dataPenyakit.nEff - 1);
        mergeSortObatByID(&dataObat, 0, dataObat.nEff - 1);
        fillIDPenyakit(dataPenyakit, listuser, &pengobatan);

        // mastermenu
        master_menu(status, &dataPenyakit, &listuser, &rumahSakit, &hashMapDokQue, &dataObat, &pengobatan, &dataObatPenyakit);

        // bagian free
        freeListPenyakit(&dataPenyakit);
        freeListUser(&listuser);
        freeQueueDiRuangan(rumahSakit, &hashMapDokQue);
        freeMatrixIdDokter(rumahSakit.dokterID, rumahSakit.baris);
        freeListObat(&dataObat);
        freeListPengobatan(&pengobatan);
        freeHashMapPenyakitObat(&dataObatPenyakit);
        freeHashMapDokterKeQueue(&hashMapDokQue);
    }
    else {
        printf("GABISA JALAN");
    }
    return 0;

}