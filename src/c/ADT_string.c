#include <stdlib.h>
#include <stdio.h>
#include "ADT_string.h"

char toLower(char c){
    if (c >= 'A' && c <= 'Z'){
        return c + 32; // 32 -> selisih upper sm lower case
    } else {
        return c;
    }
}

void createString(String* str) {
    str->data = NULL;
    str->length = 0;
}

void getString(String* str) {
    char input[MAX_STRING];
    scanf("%511s", input);
    createString(str);
    setString(str, input);
}

void freeString(String* str){
    if (str != NULL && str -> data != NULL){
        free(str->data);
        str->data = NULL;
        str->length = 0;
    }
}

void setString(String* str, const char* token){
    // Kalo udah pernah di-set, kosongin dulu
    if (str->data != NULL){
        free(str->data);
        str->data = NULL;
    }

    if (token == NULL) { // ga jadi ngestore apa-apa
        str->length = 0;
        str->data = NULL;
        return;
    }

    str->length = strlen(token);
    str->data = malloc((str->length + 1) * sizeof(char));
    // Kalo berhasil malloc
    if (str->data != NULL)
    {
        strcpy(str->data, token);
    }
}

void stripNewLine(char* str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[len - 1] = '\0';
        len--;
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

int compareInSensitive(String a, String b){
    // Cari panjang minimumnya
    int minLength;
    if (a.length >= b.length){
        minLength = b.length;
    } else {
        minLength = a.length;
    }

    for (int i = 0; i < minLength; i++){
        // Pastiin case-insensitive
        char ca = toLower(a.data[i]);
        char cb = toLower(b.data[i]);
        if (ca != cb){
            return ca - cb; // Buat nentuin mana yg duluan
        }
    }
    return a.length - b.length; // Salah satu tu awalan dari yg lain
    // < 0 -> a duluan
    // > 0 -> b duluan
    // = 0 -> sama
}