/*Common data types*/

#ifndef STRUCT_H
#define STRUCT_H

#include "boolean.h"
#include "string.h"

#define MAX_READLINE 1024
#define MAX_STRING 512
#define MAX_INPUT_MASTER_MENU 128
#define UNEXISTS -1 
// String
typedef struct
{
    int length;
    char *data;
} String;

typedef struct
{
    int obat_id;
    String nama_obat;
} obat;

typedef struct
{
    int id;
    String username;
    String password;
    String role;
    String riwayat_penyakit;

    // Info medis (buat pasien saja)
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

typedef struct
{
    int id;
    String nama_penyakit;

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
} penyakit;

typedef struct
{
    user* buffer;
    int nEff;
    int jumlah_manager;
    int jumlah_dokter;
    int jumlah_pasien;
    int capacity;
} ListUser;

typedef struct
{
    penyakit* buffer;
    int nEff;
    int capacity;
} ListPenyakit;

typedef struct
{
    obat* buffer;
    int nEff;
    int capacity;
} ListObat;

typedef struct
{
    int penyakitID;
    int* obatID; // tersusun based on urutan minum
    int jumlahObat;
    int kapasitasObat;
} PenyakitObatMap;

typedef struct
{
    PenyakitObatMap* buffer;
    int nEff;
    int capacity;
} ListMapPenyakitObat;

/* Struct pointer Queue*/
typedef struct queuenode* queueAddress; 

/* Node queue berisi ID pasien*/
typedef struct queuenode { 
    int id;
    queueAddress next; 
} QueueNode; 

/* Queue yang berisi alamat Node queue*/
typedef struct {
    int caps;
    int dalamRuangan;
    queueAddress addrHead; /* alamat penghapusan */
    queueAddress addrTail; /* alamat penambahan */
} queuePasien;

typedef struct {
    int dokterID;
    int jumlahPasien; // cuma jumlah yg lagi dalam ruangan
    int* pasienID;
    queuePasien antreanPasien;
} Ruangan;

typedef struct {
    int kolom; // Panjang
    int baris; // Lebar
    int kapasitas;
    Ruangan** ruangan;
} Denah;

typedef struct {
    int* idObat;
    int top;
} stackPerut;

typedef struct {
    int* idObat;
    int jumlahObat;
    int kapasitas;
} inventory;

typedef struct {
    stackPerut obatDiminum;
    inventory  obatDimiliki;
    int* aturanMinumObat;
    int idPemilik;
} pengobatan;

typedef struct {
    int jumlahPemilikObat;
    pengobatan* buffer;
} ListPengobatan;
// Ruangan
// typedef struct
// {
//     int kapasitas;
//     String dokter;
// }ruangan;

// // Manager
// typedef struct
// {
//     String username;
//     String password;
// }manager;


// typedef struct {
//     int patientID;
//     int* medicineIDs;    // dynamic array
//     int medCount;
// } OwnMed;


// typedef struct{
//     int medCount;
//     OwnMed* med;         // length = medCount
// } ConfigData;

// Dokter
// typedef struct
// {
//     int id;
//     String username;
//     String password;
//     String role;
//     String ruangan;
//     String riwayat_penyakit;
// }dokter;

// Pasien
// typedef struct
// {
//     int id;
//     String username;
//     String password;
//     String role;
//     String riwayat_penyakit;

//     // Info medisnya
//     float suhu_tubuh;
//     int tekanan_darah_sistolik;
//     int tekanan_darah_diastolik;
//     int detak_jantung;
//     float saturasi_oksigen;
//     int kadar_gula_darah;
//     float berat_badan;
//     int tinggi_badan;
//     int kadar_kolesterol;
//     int kadar_kolesterol_ldl;
//     int trombosit;

//     // Penyakit sm obatnya
//     String nama_penyakit;
//     obat* inventory; // simpan obat apa aja yg disuruh minum
//     obat* perut; // obat yg udh dikonsum
//     int status_obat; // 0 = blm habis, 1 = dh habis (mungkin bs dibuatin boolnya)

//     // Antreannya
//     int antrean; // urutan ke brp
//     String nama_dokter;
// }pasien;

// typedef struct
// {
//     pasien *buffer;
//     int nEff;
//     int capacity; // ni tolong kabarin perlu atau ga
// }ListPasien;

// typedef struct
// {
//     dokter *buffer;
//     int nEff;
//     int capacity; // ni tolong kabarin perlu atau ga
// }ListDokter;

#endif
