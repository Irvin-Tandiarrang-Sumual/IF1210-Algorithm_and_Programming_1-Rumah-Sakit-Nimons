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
    int nEff;
    int capacity;
    int* buffer;
} ListDinamik;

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
    ListDinamik obatID;
    boolean isOccupied;
} PenyakitObatMap;

typedef struct {
    PenyakitObatMap* buffer;
    int nEff;
    int capacity;
} HashMapPenyakitObat;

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
    int kapasitas; // cuma yg di luar aja
    queueAddress addrHead; /* alamat penghapusan */
    queueAddress addrTail; /* alamat penambahan */
} queuePasien;

typedef struct 
{
    int idDokter;
    queuePasien antrean;
    ListDinamik dalamRuangan; // yg dlm ruangan
    boolean isOccupied; // buat ksh tahu sudah terisi atau engga
} DokterQueueMap;

typedef struct
{
    DokterQueueMap* buffer;
    int nEff;
    int capacity;
} HashMapDokterQueue;

typedef struct {
    int kolom; // Panjang
    int baris; // Lebar
    int kapasitasDalam;
    int kapasitasLuar;
    int** dokterID;
} Denah;

typedef struct {
    int* idObat;
    int kapasitas;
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
    int kapasitas;
    pengobatan* buffer;
} ListPengobatan;

#endif
