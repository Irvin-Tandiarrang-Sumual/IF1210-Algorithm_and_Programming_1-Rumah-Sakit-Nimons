#include <stdlib.h>
#include <stdio.h>
#include "UTIL_validator.h"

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

float inputFloatPositif(const char* perintah) {
    float val;
    do {
        printf("  %s", perintah);
        scanf("%f", &val);
        if (val <= 0) {
            printf("  Nilai harus berupa bilangan positif.\n");
        }
    } while (val <= 0);
    return val;
}

int inputIntPositif(const char* perintah) {
    int val;
    do {
        printf("  %s", perintah);
        scanf("%d", &val);
        if (val <= 0) {
            printf("  Nilai harus berupa bilangan positif.\n");
        }
    } while (val <= 0);
    return val;
}