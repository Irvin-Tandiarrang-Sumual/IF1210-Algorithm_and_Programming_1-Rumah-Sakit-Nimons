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
    ListMapPenyakitObat dataObatPenyakit;
    HashMapDokterQueue hashMapDokQue;
    if (
        loadDataUser("src/file/datafile/user.csv", &listuser) 
        && loadObat("src/file/datafile/obat.csv", &dataObat) 
        && loadPenyakit("src/file/datafile/penyakit.csv", &dataPenyakit) 
        && loadObatPenyakit("src/file/datafile/obat_penyakit.csv", &dataObatPenyakit) 
        && loadFileConfig("src/file/datafile/config.txt", &rumahSakit, &pengobatan, &hashMapDokQue)
    ){
        printf("File berhasil dibuka\n");
        mergeSortMapPenyakitByID(&dataObatPenyakit, 0, dataObatPenyakit.nEff - 1);
        mergeSortPenyakitByID(&dataPenyakit, 0, dataPenyakit.nEff - 1);
        mergeSortObatByID(&dataObat, 0, dataObat.nEff - 1);
        master_menu(status, &dataPenyakit, &listuser, &rumahSakit, &hashMapDokQue, &dataObat, &pengobatan, &dataObatPenyakit);
    }
    else {
        printf("GABISA JALAN");
    }
    return 0;

}