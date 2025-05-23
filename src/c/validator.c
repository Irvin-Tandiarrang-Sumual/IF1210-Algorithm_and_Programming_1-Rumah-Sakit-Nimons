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

int cariPenyakitDiDerita(user pasien, ListPenyakit listPenyakit){
    for (int i = 0; i < listPenyakit.nEff; i++) {
        penyakit p = listPenyakit.buffer[i];
        if (
            pasien.suhu_tubuh >= p.suhu_tubuh_min && pasien.suhu_tubuh <= p.suhu_tubuh_max &&
            pasien.tekanan_darah_sistolik >= p.tekanan_darah_sistolik_min && pasien.tekanan_darah_sistolik <= p.tekanan_darah_sistolik_max &&
            pasien.tekanan_darah_diastolik >= p.tekanan_darah_diastolik_min && pasien.tekanan_darah_diastolik <= p.tekanan_darah_diastolik_max &&
            pasien.detak_jantung >= p.detak_jantung_min && pasien.detak_jantung <= p.detak_jantung_max &&
            pasien.saturasi_oksigen >= p.saturasi_oksigen_min && pasien.saturasi_oksigen <= p.saturasi_oksigen_max &&
            pasien.kadar_gula_darah >= p.kadar_gula_darah_min && pasien.kadar_gula_darah <= p.kadar_gula_darah_max &&
            pasien.berat_badan >= p.berat_badan_min && pasien.berat_badan <= p.berat_badan_max &&
            pasien.tinggi_badan >= p.tinggi_badan_min && pasien.tinggi_badan <= p.tinggi_badan_max &&
            pasien.kadar_kolesterol >= p.kadar_kolesterol_min && pasien.kadar_kolesterol <= p.kadar_kolesterol_max &&
            pasien.trombosit >= p.trombosit_min && pasien.trombosit <= p.trombosit_max
        ) {
            return i; // indeks penyakit yang cocok
        }
    }
    return UNEXISTS; // tidak cocok penyakit apapun
}

float hasilvalidasiInputPengguna(char *DataInputan, float BatasInputMin, float BatasInputMax, char *satuan)
{
    float input;
    boolean valid = FALSE;

    while (!valid) {
        printf("%s %s: ", DataInputan, satuan);
        scanf("%f", &input);
        if (input >= BatasInputMin && input <= BatasInputMax) {
            valid = TRUE;
        }
        else if (input < 0) {
            printf("%s harus berupa angka positif\n", DataInputan);
        }
        else if (input < BatasInputMin) {
            printf("%s data tidak valid, %s harus di atas %0.2f %s.\n", DataInputan, DataInputan, BatasInputMin, satuan);
        }

        else if (input > BatasInputMax) {
            printf("%s data tidak valid, %s harus di bawah %0.2f %s.\n", DataInputan, DataInputan, BatasInputMax, satuan);
        }
    }
    return input;
}

int CekDataUserTidakLengkap(user u) {
  
    // Cek data yang sesuai
    if (u.id == -1) return 1;
    if (u.suhu_tubuh == '\0') return 1;
    if (u.tekanan_darah_sistolik == '\0') return 1;
    if (u.tekanan_darah_diastolik == '\0') return 1;
    if (u.detak_jantung == '\0') return 1;
    if (u.saturasi_oksigen == '\0') return 1;
    if (u.kadar_gula_darah == '\0') return 1;
    if (u.berat_badan == '\0') return 1;
    if (u.tinggi_badan == '\0') return 1;
    if (u.kadar_kolesterol == '\0') return 1;
    if (u.kadar_kolesterol_ldl == '\0') return 1;
    if (u.trombosit == '\0') return 1;

    return 0; // Lengkap semua
}