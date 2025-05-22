#include <stdio.h>
#include "header/function.h"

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
<<<<<<< HEAD
    HashMapDokterQueue hashMapDokQue;
=======
>>>>>>> f48d93407795ad92f4982359ba0d1d328147bad5
    if (
        loadDataUser("src/file/datafile/user.csv", &listuser) 
        && loadObat("src/file/datafile/obat.csv", &dataObat) 
        // && loadPenyakit("src/file/datafile/penyakit.csv", &dataPenyakit) 
        && loadObatPenyakit("src/file/datafile/obat_penyakit.csv", &dataObatPenyakit) 
        && loadFileConfig("src/file/datafile/config.txt", &rumahSakit, &pengobatan, &hashMapDokQue)
    ){
        printf("File berhasil dibuka\n");
<<<<<<< HEAD
        master_menu(status, &listuser, &rumahSakit, &hashMapDokQue);
=======
        master_menu(status, &listuser, &rumahSakit, &pengobatan, &dataObat);
>>>>>>> f48d93407795ad92f4982359ba0d1d328147bad5
    }
    else {
        printf("GABISA JALAN");
    }
    return 0;

}