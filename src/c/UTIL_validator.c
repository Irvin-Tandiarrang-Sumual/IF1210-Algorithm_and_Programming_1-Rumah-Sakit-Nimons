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

float inputFloatPositif(const char* perintah, float BatasInputMin, float BatasInputMax, char *satuan) {
    float val;
    do {
        printf("  %s", perintah);
        scanf("%f", &val);
        if (val <= 0) {
            printf("  Nilai harus berupa bilangan positif.\n");
        }
        else if (val < BatasInputMin){
            printf("  Nilai harus minimal berada di %0.2f %s.\n", BatasInputMin, satuan);
        }
        else if (val > BatasInputMax){
            printf("  Nilai harus Maximal berada di %0.2f %s.\n", BatasInputMax, satuan);
        }
        
    } while (val < BatasInputMin || val > BatasInputMax || val <= 0);
    return val;
}

int inputIntPositif(const char* perintah, int BatasInputMin, int BatasInputMax, char *satuan) {
    int val;
    do {
        printf("  %s", perintah);
        scanf("%d", &val);
        if (val <= 0) {
            printf("  Nilai harus berupa bilangan positif.\n");
        }
        else if (val < BatasInputMin){
            printf("  Nilai harus minimal berada di %d %s.\n", BatasInputMin, satuan);
        }
        else if (val > BatasInputMax){
            printf("  Nilai harus Maximal berada di %d %s.\n", BatasInputMax, satuan);
        }
    } while  (val < BatasInputMin || val > BatasInputMax || val <= 0 );
    return val;
}

int CekDataUserTidakLengkap(user user) {
  
    // Cek data yang sesuai
    if (user.suhu_tubuh == '\0') return 1;
    if (user.tekanan_darah_sistolik == '\0') return 1;
    if (user.tekanan_darah_diastolik == '\0') return 1;
    if (user.detak_jantung == '\0') return 1;
    if (user.saturasi_oksigen == '\0') return 1;
    if (user.kadar_gula_darah == '\0') return 1;
    if (user.berat_badan == '\0') return 1;
    if (user.tinggi_badan == '\0') return 1;
    if (user.kadar_kolesterol == '\0') return 1;
    if (user.kadar_kolesterol_ldl == '\0') return 1;
    if (user.trombosit == '\0') return 1;

    return 0; // Lengkap semua
}