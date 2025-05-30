#include <stdio.h>
#include <stdlib.h>
#include "ADT_user.h"

void createUser(user* u)
{
    user new =
    { // Default value
        .id = 0,
        .suhu_tubuh = 0.0f,
        .tekanan_darah_sistolik = 0,
        .tekanan_darah_diastolik = 0,
        .detak_jantung = 0,
        .saturasi_oksigen = 0.0f,
        .kadar_gula_darah = 0,
        .berat_badan = 0.0f,
        .tinggi_badan = 0,
        .kadar_kolesterol = 0,
        .trombosit = 0
    };
    *u = new;
    createString(&u->username);
    createString(&u->password);
    createString(&u->role);
    createString(&u->riwayat_penyakit);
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

void setUserSehat(user* u)
{
    // Reset riwayat penyakit
    freeString(&u->riwayat_penyakit);

    // Reset kondisi medis ke sehat
    u->suhu_tubuh = 36.8f;
    u->tekanan_darah_sistolik = 115;
    u->tekanan_darah_diastolik = 75;
    u->detak_jantung = 75;
    u->saturasi_oksigen = 98.0f;
    u->kadar_gula_darah = 90;
    u->berat_badan = 65.0f;
    u->tinggi_badan = 170;
    u->kadar_kolesterol = 180;
    u->trombosit = 250;
    u->suhu_tubuh = 0;
    u->tekanan_darah_sistolik = 0;
    u->tekanan_darah_diastolik = 0;
    u->detak_jantung = 0;
    u->saturasi_oksigen = 0;
    u->kadar_gula_darah = 0;
    u->berat_badan = 0;
    u->tinggi_badan = 0;
    u->kadar_kolesterol = 0;
    u->trombosit = 0;
}


int nextIDGenerator(ListUser* DataUser) {
    if (DataUser->nEff == 0) {
        return 1; // ID awal jika belum ada user
    }

    int maxID = DataUser->buffer[0].id;
    for (int i = 1; i < DataUser->nEff; i++) {
        if (DataUser->buffer[i].id > maxID) {
            maxID = DataUser->buffer[i].id;
        }
    }

    return maxID + 1;
}

int cekRole(ListUser* DataUser, int indeks){
    // 0(bukan siapa-siapa), 1(manager), 2(dokter), 3(pasien)
    if(indeks >= 0){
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
    pengguna->saturasi_oksigen = inputFloatPositif("Saturasi Oksigen (\45): ", 10,100, "\45");
    pengguna->kadar_gula_darah = inputIntPositif("Kadar Gula Darah (mg/dL): ", 50, 500, "mg/dL");
    pengguna->kadar_gula_darah = inputIntPositif("Kadar Gula Darah (mg/dL): ", 10, 700, "mg/dL");
    pengguna->berat_badan = inputFloatPositif("Berat Badan (kg): ", 10,10000,"kg");
    pengguna->tinggi_badan = inputIntPositif("Tinggi Badan (cm): ", 10, 500,"cm");
    pengguna->kadar_kolesterol = inputIntPositif("Kadar Kolesterol (mg/dL): ", 30,300,"Mg/dl");
    pengguna->trombosit = inputIntPositif("Trombosit (ribu/µL): ", 100, 600, "ribu/µL");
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