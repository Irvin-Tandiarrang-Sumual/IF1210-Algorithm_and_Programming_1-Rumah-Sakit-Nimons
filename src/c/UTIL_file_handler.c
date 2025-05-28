#include <stdlib.h>
#include <stdio.h>
#include "UTIL_file_handler.h"

boolean loadDataUser(const char* filename, ListUser* dataUser)
{
    // FALSE -> Gagal untuk load file | True - > Berhasil untuk load file
    // Default buat 100 orang
    dataUser->capacity = 1;
    dataUser->buffer = malloc(dataUser->capacity * sizeof(user));
    dataUser->nEff = 0;

    FILE *file = fopen(filename, "r");
    if (file == NULL){
        free(dataUser->buffer);
        return FALSE;
    }

    char buffer[MAX_READLINE];
    fgets(buffer, sizeof(buffer), file); // Skip header filenya

    // Urutan user
    while (fgets(buffer, sizeof(buffer), file)){
        // Cek apakah full atau engga, kalo full reallocate memmory
        if (dataUser->nEff == dataUser->capacity){
            if(!expandUserBuffer(dataUser)){
                printf("Data User Telah Penuh\n");
                break;
            }
        }
        createUser(&dataUser->buffer[dataUser->nEff]);

        char *token = strTokenize(buffer, ",");
        int spek = 0;

        while (token != NULL)
        {
            switch (spek) {
                case 0:  // ID
                    dataUser->buffer[dataUser->nEff].id = atoi(token); 
                    break;
                case 1:  // Username
                    setString(&dataUser->buffer[dataUser->nEff].username, token); 
                    break;
                case 2:  // Password
                    setString(&dataUser->buffer[dataUser->nEff].password, token); 
                    break;
                case 3:  // Role
                    setString(&dataUser->buffer[dataUser->nEff].role, token); 
                    break;
                case 4:  // Riwayat penyakit
                    if (strlen(token) > 0) {
                        setString(&dataUser->buffer[dataUser->nEff].riwayat_penyakit, token);
                    } else {
                        // Inisialisasi string kosong jika riwayat penyakit tidak ada
                        dataUser->buffer[dataUser->nEff].riwayat_penyakit.data = malloc(1);
                        dataUser->buffer[dataUser->nEff].riwayat_penyakit.data[0] = '\0';
                        dataUser->buffer[dataUser->nEff].riwayat_penyakit.length = 0;
                    }
                    break;
                case 5:  // Suhu tubuh
                    if (dataUser->buffer[dataUser->nEff].role.data != NULL &&
                        strcmp(dataUser->buffer[dataUser->nEff].role.data, "pasien") == 0) {
                        dataUser->buffer[dataUser->nEff].suhu_tubuh = strtof(token, NULL);
                    }
                    break;
                case 6:  // Tekanan darah sistolik
                    if (dataUser->buffer[dataUser->nEff].role.data != NULL &&
                        strcmp(dataUser->buffer[dataUser->nEff].role.data, "pasien") == 0) {
                        dataUser->buffer[dataUser->nEff].tekanan_darah_sistolik = atoi(token);
                    }
                    break;
                case 7:  // Tekanan darah diastolik
                    if (dataUser->buffer[dataUser->nEff].role.data != NULL &&
                        strcmp(dataUser->buffer[dataUser->nEff].role.data, "pasien") == 0) {
                        dataUser->buffer[dataUser->nEff].tekanan_darah_diastolik = atoi(token);
                    }
                    break;
                case 8:  // Detak jantung
                    if (dataUser->buffer[dataUser->nEff].role.data != NULL &&
                        strcmp(dataUser->buffer[dataUser->nEff].role.data, "pasien") == 0) {
                        dataUser->buffer[dataUser->nEff].detak_jantung = atoi(token);
                    }
                    break;
                case 9:  // Saturasi oksigen
                    if (dataUser->buffer[dataUser->nEff].role.data != NULL &&
                        strcmp(dataUser->buffer[dataUser->nEff].role.data, "pasien") == 0) {
                        dataUser->buffer[dataUser->nEff].saturasi_oksigen = strtof(token, NULL);
                    }
                    break;
                case 10: // Kadar gula darah
                    if (dataUser->buffer[dataUser->nEff].role.data != NULL &&
                        strcmp(dataUser->buffer[dataUser->nEff].role.data, "pasien") == 0) {
                        dataUser->buffer[dataUser->nEff].kadar_gula_darah = atoi(token);
                    }
                    break;
                case 11: // Berat badan
                    if (dataUser->buffer[dataUser->nEff].role.data != NULL &&
                        strcmp(dataUser->buffer[dataUser->nEff].role.data, "pasien") == 0) {
                        dataUser->buffer[dataUser->nEff].berat_badan = strtof(token, NULL);
                    }
                    break;
                case 12: // Tinggi badan
                    if (dataUser->buffer[dataUser->nEff].role.data != NULL &&
                        strcmp(dataUser->buffer[dataUser->nEff].role.data, "pasien") == 0) {
                        dataUser->buffer[dataUser->nEff].tinggi_badan = atoi(token);
                    }
                    break;
                case 13: // Kadar kolesterol
                    if (dataUser->buffer[dataUser->nEff].role.data != NULL &&
                        strcmp(dataUser->buffer[dataUser->nEff].role.data, "pasien") == 0) {
                        dataUser->buffer[dataUser->nEff].kadar_kolesterol = atoi(token);
                    }
                    break;
                case 14: // Trombosit
                    if (dataUser->buffer[dataUser->nEff].role.data != NULL &&
                        strcmp(dataUser->buffer[dataUser->nEff].role.data, "pasien") == 0) {
                        dataUser->buffer[dataUser->nEff].trombosit = atoi(token);
                    }
                    break;
                default: break;
            }
            spek++;
            token = strTokenize(NULL, ",");
        }
        dataUser->nEff++;
    }
    //  printf("id,username,password,role,riwayat_penyakit,suhu_tubuh,tekanan_darah_sistolik,tekanan_darah_diastolik,detak_jantung,saturasi_oksigen,kadar_gula_darah,berat_badan,tinggi_badan,kadar_kolesterol,trombosit\n");

    // // Print setiap data pasien
    // for (int i = 0; i < dataUser->nEff; i++) {
    //         user u = dataUser->buffer[i];
    //         printf("%d,%s,%s,%s,%s,%.1f,%d,%d,%d,%.1f,%d,%.1f,%d,%d,%d\n",
    //             u.id,
    //             u.username.data,
    //             u.password.data,
    //             u.role.data,
    //             u.riwayat_penyakit.data,
    //             u.suhu_tubuh,
    //             u.tekanan_darah_sistolik,
    //             u.tekanan_darah_diastolik,
    //             u.detak_jantung,
    //             u.saturasi_oksigen,
    //             u.kadar_gula_darah,
    //             u.berat_badan,
    //             u.tinggi_badan,
    //             u.kadar_kolesterol,
    //             u.trombosit);
    // }
    fclose(file);
    return TRUE;
}

boolean loadPenyakit(const char* filename, ListPenyakit* dataPenyakit) {
    // False -> gagal untuk load file | True -> berhasil untuk load file
    dataPenyakit->capacity = 1; // biarin expand kelipatan 2 terus
    dataPenyakit->buffer = malloc(dataPenyakit->capacity * sizeof(penyakit));
    dataPenyakit->nEff = 0;

    // Buka file
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        free(dataPenyakit->buffer);
        return FALSE;
    }

    char buffer[MAX_READLINE];
    fgets(buffer, sizeof(buffer), file); // Skip header file

    // Urutan entri
    while (fgets(buffer, sizeof(buffer), file)) {
        // Cek apakah full atau engga, kalo full reallocate memory
        if (dataPenyakit->nEff == dataPenyakit->capacity) {
            if (!expandPenyakitBuffer(dataPenyakit)) {
                printf("Data Penyakit Telah Penuh\n");
                break;
            } 
        }
        createPenyakit(&dataPenyakit->buffer[dataPenyakit->nEff]);
        char* token = strTokenize(buffer, ",");
        int spek = 0;

        while (token != NULL) {
            switch (spek) {
                case 0:  dataPenyakit->buffer[dataPenyakit->nEff].id = atoi(token); break;
                case 1:  setString(&dataPenyakit->buffer[dataPenyakit->nEff].nama_penyakit, token); break;
                case 2:  dataPenyakit->buffer[dataPenyakit->nEff].suhu_tubuh_min = strtof(token, NULL); break;
                case 3:  dataPenyakit->buffer[dataPenyakit->nEff].suhu_tubuh_max = strtof(token, NULL); break;
                case 4:  dataPenyakit->buffer[dataPenyakit->nEff].tekanan_darah_sistolik_min = atoi(token); break;
                case 5:  dataPenyakit->buffer[dataPenyakit->nEff].tekanan_darah_sistolik_max = atoi(token); break;
                case 6:  dataPenyakit->buffer[dataPenyakit->nEff].tekanan_darah_diastolik_min = atoi(token); break;
                case 7:  dataPenyakit->buffer[dataPenyakit->nEff].tekanan_darah_diastolik_max = atoi(token); break;
                case 8:  dataPenyakit->buffer[dataPenyakit->nEff].detak_jantung_min = atoi(token); break;
                case 9:  dataPenyakit->buffer[dataPenyakit->nEff].detak_jantung_max = atoi(token); break;
                case 10: dataPenyakit->buffer[dataPenyakit->nEff].saturasi_oksigen_min = strtof(token, NULL); break;
                case 11: dataPenyakit->buffer[dataPenyakit->nEff].saturasi_oksigen_max = strtof(token, NULL); break;
                case 12: dataPenyakit->buffer[dataPenyakit->nEff].kadar_gula_darah_min = atoi(token); break;
                case 13: dataPenyakit->buffer[dataPenyakit->nEff].kadar_gula_darah_max = atoi(token); break;
                case 14: dataPenyakit->buffer[dataPenyakit->nEff].berat_badan_min = strtof(token, NULL); break;
                case 15: dataPenyakit->buffer[dataPenyakit->nEff].berat_badan_max = strtof(token, NULL); break;
                case 16: dataPenyakit->buffer[dataPenyakit->nEff].tinggi_badan_min = atoi(token); break;
                case 17: dataPenyakit->buffer[dataPenyakit->nEff].tinggi_badan_max = atoi(token); break;
                case 18: dataPenyakit->buffer[dataPenyakit->nEff].kadar_kolesterol_min = atoi(token); break;
                case 19: dataPenyakit->buffer[dataPenyakit->nEff].kadar_kolesterol_max = atoi(token); break;
                case 20: dataPenyakit->buffer[dataPenyakit->nEff].trombosit_min = atoi(token); break;
                case 21: dataPenyakit->buffer[dataPenyakit->nEff].trombosit_max = atoi(token); break;
                default: break;
            }
            spek++;
            token = strTokenize(NULL, ",");
        }
        dataPenyakit->nEff++;
    }
    printf("=== Daftar Penyakit ===\n");
    printf("Capacity: %d, nEff: %d\n", dataPenyakit->capacity, dataPenyakit->nEff);
    
    for (int i = 0; i < dataPenyakit->nEff; i++) {
        printf("\nPenyakit #%d\n", i + 1);
        printf("ID: %d\n", dataPenyakit->buffer[i].id);
        printf("Nama: %s\n", dataPenyakit->buffer[i].nama_penyakit.data);
        printf("Suhu Tubuh: %.2f - %.2f\n", 
               dataPenyakit->buffer[i].suhu_tubuh_min, 
               dataPenyakit->buffer[i].suhu_tubuh_max);
        printf("Tekanan Darah: %d/%d - %d/%d\n",
               dataPenyakit->buffer[i].tekanan_darah_sistolik_min,
               dataPenyakit->buffer[i].tekanan_darah_diastolik_min,
               dataPenyakit->buffer[i].tekanan_darah_sistolik_max,
               dataPenyakit->buffer[i].tekanan_darah_diastolik_max);
        printf("Detak Jantung: %d - %d\n",
               dataPenyakit->buffer[i].detak_jantung_min,
               dataPenyakit->buffer[i].detak_jantung_max);
        printf("Saturasi Oksigen: %.2f - %.2f\n",
               dataPenyakit->buffer[i].saturasi_oksigen_min,
               dataPenyakit->buffer[i].saturasi_oksigen_max);
        printf("Kadar Gula Darah: %d - %d\n",
               dataPenyakit->buffer[i].kadar_gula_darah_min,
               dataPenyakit->buffer[i].kadar_gula_darah_max);
        printf("Berat Badan: %.2f - %.2f\n",
               dataPenyakit->buffer[i].berat_badan_min,
               dataPenyakit->buffer[i].berat_badan_max);
        printf("Tinggi Badan: %d - %d\n",
               dataPenyakit->buffer[i].tinggi_badan_min,
               dataPenyakit->buffer[i].tinggi_badan_max);
        printf("Kadar Kolesterol: %d - %d\n",
               dataPenyakit->buffer[i].kadar_kolesterol_min,
               dataPenyakit->buffer[i].kadar_kolesterol_max);
        printf("Trombosit: %d - %d\n",
               dataPenyakit->buffer[i].trombosit_min,
               dataPenyakit->buffer[i].trombosit_max);
    }
    printf("========================\n");
    fclose(file);
    return TRUE;
}

boolean loadObat(const char* filename, ListObat* dataObat){
    // printf("TEST\n");
    // False -> gagal untuk load file | True -> berhasil untuk load file
    // Defaul 50 obat
    dataObat -> capacity = 1;
    dataObat-> buffer = malloc(dataObat->capacity * sizeof(obat));
    dataObat -> nEff = 0;

    // Buka file
    FILE* file = fopen(filename, "r");
    if (file == NULL){
        free(dataObat->buffer);
        return FALSE;
    }
    char buffer[256];
    fgets(buffer, sizeof(buffer), file); // Skip header file
    
    // Urutan obat
    while (fgets(buffer, sizeof(buffer), file)){
        // Cek apakah full atau engga, kalo full reallocate memmory
        if (dataObat->nEff == dataObat -> capacity){
            if(!expandObatBuffer(dataObat)){
                printf("Data Obat Telah Penuh\n");
                break;
            }
        }
        createObat(&dataObat->buffer[dataObat->nEff]);

        int spek = 0;
        char *token = strTokenize(buffer, ",");
        
        while (token != NULL){
            stripNewLine(token);
            switch (spek) {
                case 0: dataObat->buffer[dataObat -> nEff].obat_id = atoi(token); break;
                    // printf("ID: %d\n", dataObat->buffer[dataObat -> nEff].obat_id); break;
                case 1: setString(&dataObat->buffer[dataObat -> nEff].nama_obat, token); break;
                    // printf("Nama: %s\n", dataObat->buffer[dataObat -> nEff].nama_obat.data); break;
                default: break;
            }
            spek++;
            token = strTokenize(NULL, ",");
        }
        dataObat->nEff++;
    }
    fclose(file);
    return TRUE;
}

boolean loadObatPenyakit(const char* filename, HashMapPenyakitObat* maps){
    // False -> gagal untuk load file | True -> berhasil untuk load file
    // Default 50 entri

    // Buka file
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return FALSE;
    }

    createHashMapPenyakitObat(maps, 256);

    char buffer[256];
    fgets(buffer, sizeof(buffer), file); // Skip header file

    while (fgets(buffer, sizeof(buffer), file)) {
        char* token = strTokenize(buffer, ",");
        int spek = 0;

        int tempObatID = UNEXISTS;
        int tempPenyakitID = UNEXISTS;
        int urutanMinum = UNEXISTS;

        // Ambil data dari file obat_penyakit
        while (token != NULL){
            switch (spek) {
                case 0: tempObatID = atoi(token); break;
                case 1: tempPenyakitID = atoi(token); break;
                case 2: urutanMinum = atoi(token); break;
            }
            spek++;
            token = strTokenize(NULL, ",");
        }

        addObatToPenyakitDenganUrutan(maps, tempPenyakitID, tempObatID, urutanMinum);
    }
    fclose(file);
    // printHashMapPenyakitObat(maps);
    return TRUE;
}


void saveFileUser(const char* filename, ListUser *DataUser){
     FILE *file = fopen(filename, "w");

    // Tulis header dulu (baris pertama)
    fprintf(file, "id,username,password,role,riwayat_penyakit,suhu_tubuh,");
    fprintf(file, "tekanan_darah_sistolik,tekanan_darah_diastolik,detak_jantung,");
    fprintf(file, "saturasi_oksigen,kadar_gula_darah,berat_badan,tinggi_badan,");
    fprintf(file, "kadar_kolesterol,kadar_kolesterol_ldl,trombosit\n");

    // Tulis data user dari baris ke-2
    for (int i = 0; i < DataUser->nEff; i++){
        char line[MAX_READLINE];
        sprintf(line, "%d,%s,%s,%s,%s,%.1f,%d,%d,%d,%.1f,%d,%.1f,%d,%d,%d", 
            DataUser->buffer[i].id, 
            DataUser->buffer[i].username.data, 
            DataUser->buffer[i].password.data, 
            DataUser->buffer[i].role.data,
            DataUser->buffer[i].riwayat_penyakit.data, 
            DataUser->buffer[i].suhu_tubuh, 
            DataUser->buffer[i].tekanan_darah_sistolik, 
            DataUser->buffer[i].tekanan_darah_diastolik, 
            DataUser->buffer[i].detak_jantung,
            DataUser->buffer[i].saturasi_oksigen,
            DataUser->buffer[i].kadar_gula_darah,
            DataUser->buffer[i].berat_badan,
            DataUser->buffer[i].tinggi_badan,
            DataUser->buffer[i].kadar_kolesterol,
            DataUser->buffer[i].trombosit);
        fprintf(file, "%s\n", line);
    }
    fclose(file);
}

boolean loadFileConfig(const char* filename, Denah* rumahSakit, ListPengobatan* pengobatan, HashMapDokterQueue* map){
    FILE* file = fopen(filename, "r");
    if (file == NULL){
        return FALSE;
    }
    // Ambil input baris kolom
    char size[64];

    // Take first line
    fgets(size, sizeof(size), file);
    char* token = strTokenize(size, " \n");
    rumahSakit->baris = atoi(token); // baris
    token = strTokenize(NULL, " \n");
    rumahSakit->kolom = atoi(token); // kolom
    // printf("Panjang: %i\nLebar: %i\n", rumahSakit->kolom, rumahSakit->baris);

    // Take second line
    fgets(size, sizeof(size), file); 
    token = strTokenize(size, " \n"); // dlm ruangan maks kapasitasnya
    rumahSakit->kapasitasDalam = atoi(token);
    token = strTokenize(NULL, " \n");
    if (token == NULL){
        printf("FAILED to get kapasitas luar :v\n");
        fclose(file);
        return FALSE;
    }
    rumahSakit->kapasitasLuar = atoi(token);
    // printf("Max Pasien: %i\n", rumahSakit->kapasitas);

    // Create map based on kapasitas
    createHashMapDokterKeQueue(map, rumahSakit->baris * rumahSakit->kolom);
    
    // // Siapin ruangan
    int** matrixIdDokter = alokasiMatrixIdDokter(rumahSakit->baris, rumahSakit->kolom);

    if (matrixIdDokter == NULL){
        printf("Alokasi Gagal Matrix\n");
        fclose(file);
        return FALSE; // FAIL
    }

    rumahSakit->dokterID = matrixIdDokter;

    // Ambil info untuk masing-masing ruangan
    char buffer[MAX_READLINE];
    for (int i = 0; i < rumahSakit->baris; i++){
        for (int j = 0; j < rumahSakit->kolom; j++){
            fgets(buffer, sizeof(buffer), file); // Ambil 1 line
            token = strTokenize(buffer, " \n"); // separated by " "

            int spek = 0;
            queuePasien antrean;
            while(token != NULL){
                // printf("%s ", token);
                int value = atoi(token);
                if(spek == 0){ // ID dokter
                    if (value == 0){
                        rumahSakit->dokterID[i][j] = UNEXISTS; // artinya ga ada dokter
                    } else {
                        rumahSakit->dokterID[i][j] = value;
                        createQueue(&antrean);
                        antrean.kapasitasTotal = rumahSakit->kapasitasDalam + rumahSakit->kapasitasLuar;
                        antrean.kapasitasRuangan = rumahSakit->kapasitasDalam;
                    }
                } else if (spek >= 1 && spek <= (rumahSakit->kapasitasDalam + rumahSakit->kapasitasLuar)){ 
                    if (value != 0 && rumahSakit->dokterID[i][j] != UNEXISTS){ // Nambah kalo ga 0 aja, 0 artinya ga ada pasien
                        // printf("value: %i\n", value);
                        enqueue(&antrean, value);
                    }
                }  else {
                    break;
                }
                spek ++;
                token = strTokenize(NULL, " \n");
            }
            
            // masukkan ke map
            if(!(rumahSakit->dokterID[i][j] == UNEXISTS)){
                if (!(insertHashMapDokterKeQueue(map, rumahSakit->dokterID[i][j], antrean))){
                    printf("Insert data ke hash map gagal\n");
                    fclose(file);
                    return FALSE;
                }
            }
        }
    }

    // Ambil info tentang obat
    // take line pertama lagi (nandain berapa banyak yang punya obat)
    fgets(size, sizeof(size), file);
    token = strTokenize(size, "\n");
    pengobatan->kapasitas = atoi(token);
    // Alokasi dulu

    createListPengobatan(pengobatan, pengobatan->kapasitas);
    if (pengobatan->buffer == NULL){
        printf("Gagal mengambil data obat\n");
        fclose(file);
        return FALSE;
    }
    // Ambil info untuk masing-masing pemilik obat
    for (int i = 0; i < pengobatan->kapasitas; i++){
        fgets(buffer, sizeof(buffer), file); // Ambil 1 line
        token = strTokenize(buffer, " \n"); // separated by " "

        int spek = 0;
        while (token != NULL)
        {
            if(spek == 0){ // Isi id pemilik dulu
                insertNewPemilikObat(pengobatan, atoi(token));
            } else { // Isi id obat yg dimiliki 
                int idObatInv = atoi(token);
                if (idObatInv > 0){
                    insertListDinamik(&pengobatan->buffer[pengobatan->jumlahPemilikObat - 1].inventory, idObatInv); 
                    // printf("Parsing obatID: %d\n", atoi(token));   
                }
            }
            spek++;
            token = strTokenize(NULL, " \n");
        }        
    }

    // Ambil baris jumlah pasien yang punya stack perut
    fgets(buffer, sizeof(buffer), file);
    token = strTokenize(buffer, "\n");
    int pasienSudahMakan = atoi(token);

    for (int i = 0; i < pasienSudahMakan; i++) {
        if (fgets(buffer, sizeof(buffer), file) == NULL) {
            printf("Gagal membaca baris stack perut ke-%d\n", i + 1);
            fclose(file);
            return FALSE;
        }
        
        // buat id pasien
        token = strTokenize(buffer, " \n");
        if (token == NULL) {
            printf("Baris stack perut pasien tidak valid\n");
            fclose(file);
            return FALSE;
        }

        int idPasien = atoi(token);

        token = strTokenize(NULL, " \n"); // id pertama
        if (token == NULL) {
            printf("ID obat di stack perut tidak valid\n");
            fclose(file);
            return FALSE;
        }

        stackPerut temp;
        createStackPerut(&temp, 1);   
        while (token != NULL) {
            int idObat = atoi(token);
            if (idObat > 0){
                pushObat(&temp, idObat); // asumsikan selalu berhasil
            }
            token = strTokenize(NULL, " \n");
        }        
        

        // cek pasien udh ada atau blm
        boolean ditemukan = FALSE;

        for (int j = 0; j < pengobatan->jumlahPemilikObat; j++) {
            if (pengobatan->buffer[j].idPemilik == idPasien) {
                token = strTokenize(NULL, " \n");
                while (!stackPerutIsEmpty(temp)) {
                    pushObat(&pengobatan->buffer[j].obatDiminum, popObat(&temp));
                }
                ditemukan = TRUE;
                break;
            }
        }

        if (!ditemukan) { // tambahin baru
            insertNewPemilikObat(pengobatan, idPasien);
            int indeksDiPengobatan = pengobatan->jumlahPemilikObat - 1; // asumsiin ga bolong"
            token = strTokenize(NULL, " \n");
            while (!stackPerutIsEmpty(temp)) {
                pushObat(&pengobatan->buffer[indeksDiPengobatan].obatDiminum, popObat(&temp));
            }
        }
        freeStackPerut(&temp);
    }
    fclose(file);
    return TRUE;
}

void saveFileConfig(const char* filename, Denah rumahSakit, HashMapDokterQueue mapDokQue, ListPengobatan dataPengobatan){
    FILE* file = fopen(filename, "w");
    if (file == NULL){
        printf("Tidak dapat melakukan save file config\n");
        fclose(file);
        return;
    }
    // masukkan ukuran denah
    fprintf(file, "%i %i\n",rumahSakit.baris, rumahSakit.kolom);

    // masukkan maksimum pasien dlm maupun luar
    fprintf(file, "%i %i\n", rumahSakit.kapasitasDalam, rumahSakit.kapasitasLuar);

    // ruangan dokter sm pasiennya masing"
    for (int i = 0; i < rumahSakit.baris; i++){
        for (int j = 0; j < rumahSakit.kolom; j++){
            int idDokter  = rumahSakit.dokterID[i][j];
            if (idDokter == UNEXISTS) {
                fprintf(file, "%i", 0);
            } else {
                fprintf(file, "%i", idDokter);
                queuePasien* antrean = getHashMapDokterKeQueue(&mapDokQue, idDokter);
                if (antrean != NULL && antrean->addrHead != NULL){
                    queueAddress current = antrean->addrHead;
                    while (current != NULL)
                    {
                        fprintf(file, " %i", current->id);
                        current = current->next;
                    }
                } else { // kalo ga ada antrean di ruangan dokter
                    fprintf(file, " 0");
                }
            }
            fprintf(file, "\n");
        }
    }
    // bagian load obat
    // hitung dl brp yg punya
    int jumlahPemilikInventori = 0;
    for (int i = 0; i < dataPengobatan.kapasitas; i++) {
        if (dataPengobatan.buffer[i].inventory.nEff > 0) {
            jumlahPemilikInventori++;
        }
    }
    fprintf(file, "%i\n", jumlahPemilikInventori);

    // masukkan yg punya inventori sm obat"nya
    for (int i = 0; i < dataPengobatan.kapasitas; i++){
        if (dataPengobatan.buffer[i].inventory.nEff > 0){
            fprintf(file, "%i", dataPengobatan.buffer[i].idPemilik);
            for (int j = 0; j < dataPengobatan.buffer[i].inventory.capacity; j++){
                if (dataPengobatan.buffer[i].inventory.buffer[j] != UNEXISTS){
                    fprintf(file, " %i", dataPengobatan.buffer[i].inventory.buffer[j]);
                }
            }
            fprintf(file, "\n");
        }
    }

    // hitung yg punya stack
    int jumlahSudahMinum = 0;
    for (int i = 0; i < dataPengobatan.kapasitas; i++){
        if (!stackPerutIsEmpty(dataPengobatan.buffer[i].obatDiminum)){
            jumlahSudahMinum++;
        }
    }
    fprintf(file, "%i\n", jumlahSudahMinum);
    // tulis isi id yg punya stack sm isinya
    for(int i = 0; i < dataPengobatan.kapasitas; i++){
        if (!stackPerutIsEmpty(dataPengobatan.buffer[i].obatDiminum)){
            fprintf(file, "%i", dataPengobatan.buffer[i].idPemilik);
            for(int j = dataPengobatan.buffer[i].obatDiminum.top; j >= 0; j--){
                fprintf(file, " %i", dataPengobatan.buffer[i].obatDiminum.idObat[j]);
            }
            fprintf(file, "\n");
        }
    }
    fclose(file);
}

