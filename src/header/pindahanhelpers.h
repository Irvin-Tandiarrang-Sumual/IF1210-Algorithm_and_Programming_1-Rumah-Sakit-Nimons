#ifndef HELPERS_H
#define HELPERS_H

#include "struct.h"
#include "string.h"
#include "stdlib.h"


// inisialisasi ADT USER
void createuser(user *datauser){
    datauser->id = 0;
    strcpy(datauser->username, "NULL");
    strcpy(datauser->role, "NULL");
    strcpy(datauser->riwayat_penyakit, "NULL");
    datauser->suhu_tubuh =0;
    datauser->tekanan_darah_sistolik = 0;
    datauser->tekanan_darah_diastolik = 0;
    datauser->detak_jantung = 0;
    datauser->saturasi_oksigen = 0;
    datauser->kadar_gula_darah = 0;
    datauser->berat_badan = 0;
    datauser->tinggi_badan = 0;
    datauser->kadar_kolesterol = 0;
    datauser->kadar_kolesterol_ldl = 0;
    datauser->trombosit =0;

}


// Registrasi
boolean validasi_syntax_password(char *password); // syntax
boolean validasi_syntax_username(char *username); // syntax
void create_pasien(pasien pasien, char *username, char *password);

// Lupa password
char* run_length_encoding(char *username);


void own_fscanf();


char *own_strtok(char *string, char delimiter){
    static char *buffer = NULL; // inisialisasi string dengan NULL
    static int posisi = 0; // inisialiasi posisi iterasi

    // Cek jika string baru diberikan, inisialisai buffer dengan string
    if (string != NULL){
        buffer = string;
        posisi = 0;
    }
    // cek buffer sudah diakhir posisi string
    if (buffer == NULL || buffer[posisi] == '\0'){ 
        return NULL;
    }

    // Lewati semua delimiter di awal
    while (buffer[posisi] == delimiter){
        posisi++;
    }
    
    // simpan posisi awal token
    int start = posisi;

    while (buffer[posisi] != '\0' && buffer[posisi] != delimiter){
        posisi++;
    }
    if (buffer[posisi] == delimiter) {
        buffer[posisi] = '\0';
        posisi++; // Pindah ke karakter setelah delimiter
    }

    return &buffer[start];
}

void own_sscanf();

void saving_to_csv(manager manager, ListDokter dokter, ListPasien pasien);

// Loader from a file
void load_user(char *line, user *datauser){
    char *token = own_strtok(line, ',');
    if (token) datauser->id = atoi(token);

    if ((token = own_strtok(NULL, ',')) && token[0] != '\0'){
        strcpy(datauser->username, token);
    }
    if ((token = own_strtok(NULL, ',')) && token[0] != '\0'){
        strcpy(datauser->password, token);
    }
    if ((token = own_strtok(NULL, ',')) && token[0] != '\0'){
        strcpy(datauser->role, token);
    }if ((token = own_strtok(NULL, ',')) && token[0] != '\0'){
        strcpy(datauser->riwayat_penyakit, token);
    }
    // Membuat makro 
    #define PARSE_INT(field)\
        if ((token = own_strtok(NULL, ',')) && token[0] != '\0')\
            datauser->field = atoi(token);
    
    PARSE_INT(suhu_tubuh);
    PARSE_INT(tekanan_darah_sistolik);
    PARSE_INT(tekanan_darah_diastolik);
    PARSE_INT(detak_jantung);
    PARSE_INT(saturasi_oksigen);
    PARSE_INT(kadar_gula_darah);
    PARSE_INT(berat_badan);
    PARSE_INT(tinggi_badan);
    PARSE_INT(kadar_kolesterol);
    PARSE_INT(kadar_kolesterol_ldl);
    PARSE_INT(trombosit);
}
void load_penyakit();
void load_obat();
void load_obat_penyakit();
void load_config();

void binarysearch_pasien();
void mergesort_pasien();
void to_lower();


#endif
