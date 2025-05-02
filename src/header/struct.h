/*Common data types*/

#ifndef STRUCT_H
#define STRUCT_H

#include "boolean.h"
#include  "string.h"

#define MAX_STRING 100
#define MAX_READLINE 1024

// data user
typedef struct
{
    int id;
    char username[MAX_STRING];
    char password[MAX_STRING];
    char role[MAX_STRING];
    char riwayat_penyakit[MAX_STRING];

    // Info medisnya
    float suhu_tubuh;
    int tekanan_darah_sistolik;
    int tekanan_darah_diastolik;
    int detak_jantung;
    float saturasi_oksigen;
    int kadar_gula_darah;
    float berat_badan;
    int tinggi_badan;
    int kadar_kolesterol;
    int kadar_kolesterol_ldl;
    int trombosit;
} user;




// Manager
typedef struct
{
    char username[MAX_STRING];
    char password[MAX_STRING];
}manager;

// Obat
typedef struct
{
    int obat_id;
    int penyakit_id;
    int urutan_minum; // ideal yg dari dokter
}obat;

// Dokter
typedef struct
{
    int id;
    char username[MAX_STRING];
    char password[MAX_STRING];
    char role[MAX_STRING];
    char ruangan[MAX_STRING];
    char riwayat_penyakit[MAX_STRING];
}dokter;


// Pasien
typedef struct
{
    int id;
    char username[MAX_STRING];
    char password[MAX_STRING];
    char role[MAX_STRING];
    char riwayat_penyakit[MAX_STRING];

    // Info medisnya
    float suhu_tubuh;
    int tekanan_darah_sistolik;
    int tekanan_darah_diastolik;
    int detak_jantung;
    float saturasi_oksigen;
    int kadar_gula_darah;
    float berat_badan;
    int tinggi_badan;
    int kadar_kolesterol;
    int kadar_kolesterol_ldl;
    int trombosit;

    // Penyakit sm obatnya
    char nama_penyakit;
    obat* inventory; // simpan obat apa aja yg disuruh minum
    obat* perut; // obat yg udh dikonsum
    int status_obat; // 0 = blm habis, 1 = dh habis (mungkin bs dibuatin boolnya)

    // Antreannya
    int antrean; // urutan ke brp
    char nama_dokter[MAX_STRING];
}pasien;

// Ruangan
typedef struct
{
    int kapasitas;
    char dokter[MAX_STRING];
    pasien* all;
    pasien* queue;
}ruangan;


// Penyakit
typedef struct
{
    int id;
    char nama_penyakit;

    // range diagnosis
    float suhu_tubuh_min;
    float suhu_tubuh_max;
    int tekanan_darah_sistolik_min;
    int tekanan_darah_sistolik_max;
    int tekanan_darah_diastolik_min;
    int tekanan_darah_diastolik_max;
    int detak_jantung_min;
    int detak_jantung_max;
    float saturasi_oksigen_min;
    float saturasi_oksigen_max;
    int kadar_gula_darah_min;
    int kadar_gula_darah_max;
    float berat_badan_min;
    float berat_badan_max;
    int tinggi_badan_min;
    int tinggi_badan_max;
    int kadar_kolesterol_min;
    int kadar_kolesterol_max;
    int trombosit_min;
    int trombosit_max;
}penyakit;

typedef struct
{
    pasien *buffer;
    int nEff;
    int capacity; // ni tolong kabarin perlu atau ga
}ListPasien;

typedef struct
{
    dokter *buffer;
    int nEff;
    int capacity; // ni tolong kabarin perlu atau ga
}ListDokter;

#endif
