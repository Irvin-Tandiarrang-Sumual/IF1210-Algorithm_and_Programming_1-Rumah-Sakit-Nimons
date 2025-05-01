#ifndef HELPERS_H
#define HELPERS_H

#include "struct.h"

// Loader from a file
void load_user();
void load_penyakit();
void load_obat();
void load_obat_penyakit();
void load_config();

void binarysearch_pasien();
void mergesort_pasien();

void to_lower(String str){
    for (int i = 0; i < str.length; i++) {
        char c = str.data[i];
        if (c >= 'A' && c <= 'Z') { // Jika c itu huruf besar
            str.data[i] = c + ('a' - 'A'); // Ubah jd huruf kecil
        }
    }
}

// Registrasi
boolean validasi_syntax_password(String password); // syntax
boolean validasi_syntax_username(String username); // syntax
void create_pasien(pasien pasien, String username, String password);

// Lupa password
String run_length_encoding(String username){
    String res;
    res.data = malloc(username.length * 2 + 1); //kata chatgpt segini dah aman aowakowakoawk 
    int sum = 1;
    int j = 0;
    for (int i = 1; i <= username.length; i++){
        if (i < username.length && username.data[i] == username.data[i-1]){
            sum++;
        }
        else {
            if (sum > 1){
                char digit = sum + '0'; // Ini baru bisa menangani kasus klo characternya berulang kurang dr 10 kali 
                res.data[j] = digit; // jd klo misalnya AAAAAAAAAA dia bakal error, nanti mau gw ubah lagi
                res.data[j+1] = username.data[i-1];
                j += 2;
            }
            else {
                res.data[j] = username.data[i-1];
                j++;
            }
            sum = 1;
        }
    }
    res.length = j;
    res.data[j] = '\0';
    return res;
}
void own_fscanf();
void own_strtok();
void own_sscanf();

void saving_to_csv(manager manager, dokter arr_dokter[], pasien arr_pasien[]);

#endif
