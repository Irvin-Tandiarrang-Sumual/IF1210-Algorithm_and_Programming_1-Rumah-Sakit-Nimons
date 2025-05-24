#include <stdio.h>
#include <stdlib.h>
#include "ADT_user.h"

void createUser(user* u)
{
    user new =
    { // Default value
        .id = 0,
        .username = {0, NULL},
        .password = {0, NULL},
        .role = {0, NULL},
        .riwayat_penyakit = {0, NULL},
        .suhu_tubuh = 0.0f,
        .tekanan_darah_sistolik = 0,
        .tekanan_darah_diastolik = 0,
        .detak_jantung = 0,
        .saturasi_oksigen = 0.0f,
        .kadar_gula_darah = 0,
        .berat_badan = 0.0f,
        .tinggi_badan = 0,
        .kadar_kolesterol = 0,
        .kadar_kolesterol_ldl = 0,
        .trombosit = 0
    };
    *u = new;
}

boolean expandUserBuffer(ListUser* dataUser){
    dataUser -> capacity *= 2;
    user* temp = realloc(dataUser->buffer, dataUser->capacity * sizeof(user));
    if (temp == NULL)
    {
        return FALSE; // Failed to expand
    }
    dataUser->buffer = temp;
    return TRUE; // Success
}

void setUserSehat(user* u, user current)
{
    user userSehat =
    {
        .id = 0,
        .username = {0, NULL},
        .password = {0, NULL},
        .role = {0, NULL},
        .riwayat_penyakit = {0, NULL},
        .suhu_tubuh = 36.8f,
        .tekanan_darah_sistolik = 115,
        .tekanan_darah_diastolik = 75,
        .detak_jantung = 75,
        .saturasi_oksigen = 98.0f,
        .kadar_gula_darah = 90,
        .berat_badan = 65.0f,
        .tinggi_badan = 170,
        .kadar_kolesterol = 180,
        .kadar_kolesterol_ldl = 100,
        .trombosit = 250
    };

    userSehat.id = current.id;
    setString(&userSehat.username, current.username.data);
    setString(&userSehat.password, current.password.data);
    setString(&userSehat.role, current.role.data);
    setString(&userSehat.riwayat_penyakit, "sehat");

    *u = userSehat;
}

int randomIDGenerator(ListUser* DataUser){
    // Sort dulu
    mergeSortID(DataUser, 0, DataUser->nEff - 1,FALSE);
    /*Menghasilkan ID random yang belum terdaftar*/
    int min = 1000000;
    int max = 9999999;
    int random;
    do{
        random = min + rand() % (max - min + 1);
    } while ((binarySearchID(DataUser->buffer, 0, DataUser->nEff - 1, random) != UNEXISTS));
    return random;
}

int cekRole(ListUser* DataUser, int indeks){
    // 0(bukan siapa-siapa), 1(manager), 2(dokter), 3(pasien)
    if(indeks > 0){
        if (strcmp(DataUser->buffer[indeks].role.data, "manager") == 0){
            return 1;
        } else if (strcmp(DataUser->buffer[indeks].role.data, "dokter") == 0){
            return 2;
        } else if (strcmp(DataUser->buffer[indeks].role.data, "pasien") == 0){
            return 3;
        }
    }
    return 0;
}

void freeListUser(ListUser* DataUser){
    for (int i = 0; i < DataUser->nEff; i++){
        freeString(&DataUser->buffer[i].username);
        freeString(&DataUser->buffer[i].password);
        freeString(&DataUser->buffer[i].role);
        freeString(&DataUser->buffer[i].riwayat_penyakit);
    }
    free(DataUser->buffer);
    DataUser->buffer = NULL;
}

void inputDataMedis(user* pengguna) {
    pengguna->suhu_tubuh = inputFloatPositif("Suhu Tubuh (Celcius): ", 0,70,"°C");
    
    printf("  Tekanan Darah (sistol/diastol, contoh 120 80): ");
    do {
        scanf("%d %d", &(pengguna->tekanan_darah_sistolik), &(pengguna->tekanan_darah_diastolik));
        if (pengguna->tekanan_darah_sistolik <= 0 || pengguna->tekanan_darah_diastolik <= 0) {
            printf("  Keduanya harus berupa bilangan positif.\n");
            printf("  Tekanan Darah (sistol/diastol, contoh 120 80): ");
        }
    } while (pengguna->tekanan_darah_sistolik <= 0 || pengguna->tekanan_darah_diastolik <= 0);

    pengguna->detak_jantung = inputIntPositif("Detak Jantung (bpm): ", 40, 240, "bpm");
    pengguna->saturasi_oksigen = inputFloatPositif("Saturasi Oksigen (%%): ", 10,100,"%%");
    pengguna->kadar_gula_darah = inputIntPositif("Kadar Gula Darah (mg/dL): ", 240, 700, "mg/dL");
    pengguna->berat_badan = inputFloatPositif("Berat Badan (kg): ", 10,10000,"kg");
    pengguna->tinggi_badan = inputIntPositif("Tinggi Badan (cm): ", 10, 500,"cm");
    pengguna->kadar_kolesterol = inputIntPositif("Kadar Kolesterol (mg/dL): ", 30,300,"Mg/dl");
    pengguna->kadar_kolesterol_ldl = inputIntPositif("Kadar Kolesterol LDL (mg/dL): ", 100,500,"mg/dl");
    pengguna->trombosit = inputIntPositif("Trombosit (ribu/µL): ", 100000, 600000, "ribu/µL");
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