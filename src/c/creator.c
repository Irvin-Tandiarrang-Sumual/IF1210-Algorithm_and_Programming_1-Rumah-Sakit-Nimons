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

boolean expandObatPenyakitBuffer(ListObatPenyakit* dataObatPenyakit){
    dataObatPenyakit->capacity *= 2;
    obat_penyakit* temp = realloc(dataObatPenyakit->buffer, dataObatPenyakit->capacity * sizeof(obat_penyakit));
    if (temp == NULL) {
        return FALSE; // Failed to expand
    }
    dataObatPenyakit->buffer = temp;
    return TRUE; // Success
}

boolean expandPenyakitBuffer(ListPenyakit* dataPenyakit) {
    dataPenyakit->capacity *= 2;
    penyakit* temp = realloc(dataPenyakit->buffer, dataPenyakit->capacity * sizeof(penyakit));
    if (temp == NULL) {
        return FALSE; // Failed to expand
    }
    dataPenyakit->buffer = temp;
    return TRUE; // Success
}

void createString(String* str) {
    str->data = NULL;
    str->length = 0;
}

void setString(String* str, const char* token){
    // Kalo udah pernah di-set, kosongin dulu
    if (str->data != NULL){
        free(str->data);
    }

    str->length = strlen(token);
    str->data = malloc((str->length + 1) * sizeof(char));
    // Kalo berhasil malloc
    if (str->data != NULL)
    {
        strcpy(str->data, token);
    }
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
    } while ((binarySearchID(DataUser->buffer, 0, DataUser->nEff - 1, random) != -1));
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

void freeString(String* str){
    if (str != NULL && str -> data != NULL){
        free(str->data);
        str->data = NULL;
        str->length = 0;
    }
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

// Fungsi untuk mengkonversi kode ruangan ke ID numerik
int kodeRuanganKeId(Denah* rumahSakit, const char* kode) {
    // Ambil huruf baris (A-Z)
    char huruf = kode[0];
    int baris = huruf - 'A'; // A=0, B=1, ..., Z=25
    // Ambil angka kolom
    int kolom = atoi(kode + 1) - 1; // "1" -> 0, "2" -> 1, dst
    // Validasi
    return baris * rumahSakit->kolom + kolom + 1; // ID dimulai dari 1
}

// Fungsi untuk mengkonversi ID numerik ke kode ruangan
String idKeKodeRuangan(Denah* rumahSakit, int id) {
    String result;
    createString(&result);
    
    // Konversi ID ke kode ruangan
    id--; // Basis 0
    int baris = id / rumahSakit->kolom;
    int kolom = id % rumahSakit->kolom;
    
    char temp[12];  
    // Format kode ruangan (A1, B2, dst)
    temp[0] = 'A' + baris;
    
    // Gunakan snprintf untuk mencegah buffer overflow
    snprintf(temp + 1, sizeof(temp) - 1, "%d", kolom + 1);
    
    setString(&result, temp);
    return result;
}