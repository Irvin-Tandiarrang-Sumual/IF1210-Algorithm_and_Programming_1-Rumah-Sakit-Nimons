#include <stdlib.h>
#include <stdio.h>
#include "validator.h"

boolean validateUsernameSyntax(String username){
    // Valid cuma kalo terdiri dari huruf kecil & huruf kapital saja
    for (int i = 0; i < username.length; i++){
        char c = username.data[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))){
            return FALSE;
        }
    }
    return TRUE;
}

boolean validatePasswordSyntax(String password){
    // Valid buat semua huruf, angka, dan simbol
    for (int i = 0; i < password.length; i++){
        char c = password.data[i];
        if (!(c >= '!' && c <= '~')){
            return FALSE;
        }
    }
    return TRUE;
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

int userExists(ListUser* DataUser, String username){
    for (int i = 0; i < DataUser->nEff; i++){
        if (compareInSensitive(username, DataUser->buffer[i].username) == 0){ // Ketemu
            return i;
        }
    }   
    return UNEXISTS; // Not found
}

int riwayatPenyakitExists(ListUser* DataUser, String penyakit){
    for (int i = 0; i < DataUser->nEff; i++){
        if (compareInSensitive(penyakit, DataUser->buffer[i].riwayat_penyakit) == 0){ // Ketemu
            return i;
        }
    }   
    return UNEXISTS; // Not found
}