#include <stdlib.h>
#include <stdio.h>
#include "creator.h"

char toLower(char c){
    if (c >= 'A' && c <= 'Z'){
        return c + 32; // 32 -> selisih upper sm lower case
    } else {
        return c;
    }
}

void createUser(user* u)
{
    user new =
    { // Default value
        .id = 0,
        .username = {0, NULL},
        .password = {0, NULL},
        .role = {0, NULL},
        .riwayat_penyakit = {0, NULL},
        .suhu_tubuh = 0.0f,
        .tekanan_darah_sistolik = 0,
        .tekanan_darah_diastolik = 0,
        .detak_jantung = 0,
        .saturasi_oksigen = 0.0f,
        .kadar_gula_darah = 0,
        .berat_badan = 0.0f,
        .tinggi_badan = 0,
        .kadar_kolesterol = 0,
        .kadar_kolesterol_ldl = 0,
        .trombosit = 0
    };
    *u = new;
}

boolean expandUserBuffer(ListUser* dataUser){
    dataUser -> capacity *= 2;
    user* temp = realloc(dataUser->buffer, dataUser->capacity * sizeof(user));
    if (temp == NULL)
    {
        return FALSE; // Failed to expand
    }
    dataUser->buffer = temp;
    return TRUE; // Success
}

boolean expandObatBuffer(ListObat* dataObat){
    dataObat->capacity *= 2;
    obat* temp = realloc(dataObat->buffer, dataObat->capacity * sizeof(obat));
    if (temp == NULL) {
        return FALSE; // Failed to expand
    }
    dataObat->buffer = temp;
    return TRUE; // Success
}

boolean expandObatPenyakitBuffer(ListMapPenyakitObat* maps){
    maps->capacity *= 2;
    PenyakitObatMap* temp = realloc(maps->buffer, maps->capacity * sizeof(PenyakitObatMap));
    if (temp == NULL) {
        return FALSE; // Failed to expand
    }
    maps->buffer = temp;
    return TRUE; // Success
}

boolean expandPenyakitBuffer(ListPenyakit* dataPenyakit) {
    int newCapacity = dataPenyakit->capacity * 2;
    penyakit* temp = realloc(dataPenyakit->buffer, newCapacity * sizeof(penyakit));
    if (temp == NULL) {
        return FALSE; // Failed to expand
    }
    dataPenyakit->buffer = temp;
    dataPenyakit->capacity = newCapacity;
    return TRUE; // Success
}

char* strTokenize(char* str, const char* pemisah){
    static char* buffer = NULL; // Inisialisasi string dengan NULL
    if (str != NULL){
        buffer = str;
    }

    if (buffer == NULL){
        return NULL;
    }

    // Skip pemisah yg di awal
    while (*buffer && strchr(pemisah, *buffer)){
        buffer++;
    }

    if (*buffer == '\0'){
        return NULL;
    }

    char* start = buffer;

    // Find the next delimiter
    while (*buffer && !strchr(pemisah, *buffer)){
        buffer++;
    }

    if (*buffer){
        *buffer = '\0';
        buffer++;
    }
    else{
        buffer = NULL;
    }
    return start;
}

String runLengthEncoding(String word){
    if (word.length == 0) {
        String empty = {0, NULL};
        return empty;
    }
    // Maksimal 2 digit
    String temp;
    temp.data = malloc(((word.length * 3) + 1) * sizeof(char));

    int enIdx = 0;
    int count = 1;
    for (int i = 1; i < word.length; i++){
        // Hitung kalo ketemu huruf yang sama
        if (word.data[i - 1] == word.data[i]){
            count ++;
        }
        else{
            // store resultnya dulu
            if (count > 1){ // Case 2 digit
                if (count >= 10){
                    temp.data[enIdx] = (count / 10) + '0';
                    enIdx ++;
                }
                temp.data[enIdx] = (count % 10) + '0';
                enIdx++;
            }
            temp.data[enIdx] = word.data[i - 1];
            enIdx++;
            count = 1; // resetting
        }
    }
    // Final char
    if (count > 1){ // Case 2 digit
        if (count >= 10){
            temp.data[enIdx] = (count / 10) + '0';
            enIdx ++;
        }
        temp.data[enIdx] = (count % 10) + '0';
        enIdx++;
    }
    temp.data[enIdx] = word.data[word.length - 1];
    enIdx ++;
    temp.data[enIdx] = '\0';

    // Copying to compress the size fitted perfectly
    String encoded = {0, NULL};
    setString(&encoded, temp.data);
    free(temp.data);

    // Free temp
    return encoded;
}

int randomIDGenerator(ListUser* DataUser){
    // Sort dulu
    mergeSortID(DataUser, 0, DataUser->nEff - 1,FALSE);
    /*Menghasilkan ID random yang belum terdaftar*/
    int min = 1000000;
    int max = 9999999;
    int random;
    do{
        random = min + rand() % (max - min + 1);
    } while ((binarySearchID(DataUser->buffer, 0, DataUser->nEff - 1, random) != UNEXISTS));
    return random;
}

int cekRole(ListUser* DataUser, int indeks){
    // 0(bukan siapa-siapa), 1(manager), 2(dokter), 3(pasien)
    if(indeks > 0){
        if (strcmp(DataUser->buffer[indeks].role.data, "manager") == 0){
            return 1;
        } else if (strcmp(DataUser->buffer[indeks].role.data, "dokter") == 0){
            return 2;
        } else if (strcmp(DataUser->buffer[indeks].role.data, "pasien") == 0){
            return 3;
        }
    }
    return 0;
}

void freeListUser(ListUser* DataUser){
    for (int i = 0; i < DataUser->nEff; i++){
        freeString(&DataUser->buffer[i].username);
        freeString(&DataUser->buffer[i].password);
        freeString(&DataUser->buffer[i].role);
        freeString(&DataUser->buffer[i].riwayat_penyakit);
    }
    free(DataUser->buffer);
    DataUser->buffer = NULL;
}

String nomorKeKodeRuangan(Denah* rumahSakit, int nomor) {  // hrsnya ga kepake
    String result;
    createString(&result);

    int baris = nomor / rumahSakit->kolom;   
    int kolom = nomor % rumahSakit->kolom;   

    char kode[16];
    snprintf(kode, sizeof(kode), "%c%d", 'A' + baris, kolom + 1);

    setString(&result, kode);
    return result;
}

void setUserSehat(user* u, user current)
{
    user userSehat =
    {
        .id = 0,
        .username = {0, NULL},
        .password = {0, NULL},
        .role = {0, NULL},
        .riwayat_penyakit = {0, NULL},
        .suhu_tubuh = 36.8f,
        .tekanan_darah_sistolik = 115,
        .tekanan_darah_diastolik = 75,
        .detak_jantung = 75,
        .saturasi_oksigen = 98.0f,
        .kadar_gula_darah = 90,
        .berat_badan = 65.0f,
        .tinggi_badan = 170,
        .kadar_kolesterol = 180,
        .kadar_kolesterol_ldl = 100,
        .trombosit = 250
    };

    userSehat.id = current.id;
    setString(&userSehat.username, current.username.data);
    setString(&userSehat.password, current.password.data);
    setString(&userSehat.role, current.role.data);
    setString(&userSehat.riwayat_penyakit, "sehat");

    *u = userSehat;
}