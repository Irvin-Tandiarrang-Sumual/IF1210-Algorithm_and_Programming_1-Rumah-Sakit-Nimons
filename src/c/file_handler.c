#include <stdlib.h>
#include <stdio.h>
#include "file_handler.h"

boolean loadDataUser(const char* filename, ListUser* dataUser)
{
    // FALSE -> Gagal untuk load file | True - > Berhasil untuk load file
    // Default buat 100 orang
    dataUser->capacity = 100;
    dataUser->buffer = malloc(dataUser->capacity * sizeof(user));
    dataUser->jumlah_manager = 1;
    dataUser->jumlah_pasien = 0;
    dataUser->jumlah_dokter = 0;
    dataUser->nEff = 0;

    FILE *file = fopen(filename, "r");
    if (file == NULL){
        return FALSE;
    }

    char buffer[512];
    fgets(buffer, sizeof(buffer), file); // Skip header filenya

    // Urutan user
    int user_index = 0;
    while (fgets(buffer, sizeof(buffer), file)){
        char *token = strTokenize(buffer, ",");
        int spek = 0;
        dataUser->nEff = user_index + 1;

        // Cek apakah full atau engga, kalo full reallocate memmory
        if (dataUser->nEff == dataUser->capacity){
            if(!expandUserBuffer(dataUser)){
                printf("Data User Telah Penuh\n");
                break;
            }
        }

        while (token != NULL)
        {
            if (spek == 0) // ID
            {
                dataUser->buffer[user_index].id = atoi(token);
                // printf("%i\n", dataUser->buffer[user_index].id);
            }
            else if (spek == 1) // Username
            {
                setString(&dataUser->buffer[user_index].username, token);
                // printf("%s\n", dataUser->buffer[user_index].username.data);
            }
            else if (spek == 2) // Password
            {
                setString(&dataUser->buffer[user_index].password, token);
                // printf("%s\n", dataUser->buffer[user_index].password.data);
            }
            else if (spek == 3) // Role
            {
                setString(&dataUser->buffer[user_index].role, token);
                if (strcmp(token, "pasien") == 0)
                {
                    dataUser->jumlah_pasien += 1;
                }
                else if (strcmp(token, "dokter") == 0)
                {
                    dataUser->jumlah_dokter += 1;
                }
                // printf("%s\n", dataUser->buffer[user_index].role.data);
            }
            else if (spek == 4) // Riwayat penyakit
            {
                setString(&dataUser->buffer[user_index].riwayat_penyakit, token);
                // printf("%s\n", dataUser->buffer[user_index].riwayat_penyakit.data);
            }
            else if (spek == 5) // Suhu tubuh
            {
                if (strcmp(dataUser->buffer[user_index].role.data, "pasien") == 0)
                {
                    dataUser->buffer[user_index].suhu_tubuh = strtof(token, NULL);
                }
                // printf("%.1f\n", users.buffer[user_index].suhu_tubuh);
            }
            else if (spek == 6) // Tekanan darah sistolik
            {
                if (strcmp(dataUser->buffer[user_index].role.data, "pasien") == 0)
                {
                    dataUser->buffer[user_index].tekanan_darah_sistolik = atoi(token);
                }
            }
            else if (spek == 7) // Tekanan darah diastolik
            {
                if (strcmp(dataUser->buffer[user_index].role.data, "pasien") == 0)
                {
                    dataUser->buffer[user_index].tekanan_darah_diastolik = atoi(token);
                }
            }
            else if (spek == 8) // Detak jantung
            {
                if (strcmp(dataUser->buffer[user_index].role.data, "pasien") == 0)
                {
                    dataUser->buffer[user_index].detak_jantung = atoi(token);
                }
            }
            else if (spek == 9) // Saturasi oksigen
            {
                if (strcmp(dataUser->buffer[user_index].role.data, "pasien") == 0)
                {
                    dataUser->buffer[user_index].saturasi_oksigen = strtof(token, NULL);
                }
            }
            else if (spek == 10) // Kadar gula darah
            {
                if (strcmp(dataUser->buffer[user_index].role.data, "pasien") == 0)
                {
                    dataUser->buffer[user_index].kadar_gula_darah = atoi(token);
                }
            }
            else if (spek == 11) // Berat badan
            {
                if (strcmp(dataUser->buffer[user_index].role.data, "pasien") == 0)
                {
                    dataUser->buffer[user_index].berat_badan = strtof(token, NULL);
                }
            }
            else if (spek == 12) // Tinggi badan
            {
                if (strcmp(dataUser->buffer[user_index].role.data, "pasien") == 0)
                {
                    dataUser->buffer[user_index].tinggi_badan = atoi(token);
                }
            }
            else if (spek == 13) // Kadar kolesterol
            {
                if (strcmp(dataUser->buffer[user_index].role.data, "pasien") == 0)
                {
                    dataUser->buffer[user_index].kadar_kolesterol = atoi(token);
                }
            }
            else if (spek == 14) // Kadar kolesterol ldl
            {
                if (strcmp(dataUser->buffer[user_index].role.data, "pasien") == 0)
                {
                    dataUser->buffer[user_index].kadar_kolesterol_ldl = atoi(token);
                }
            }
            else if (spek == 15) // Trombosit
            {
                if (strcmp(dataUser->buffer[user_index].role.data, "pasien") == 0)
                {
                    dataUser->buffer[user_index].trombosit = atoi(token);
                }
            }
            else // Not valid
            {
                break;
            }
            spek++;
            token = strTokenize(NULL, ",");
        }
        user_index++;
    }
    return TRUE;
}

boolean loadPenyakit(const char* filename, ListPenyakit* dataPenyakit);
/* Fungsi untuk melakukan load data penyakit dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */

boolean loadObat(const char* filename, ListObat* dataObat);
/* Fungsi untuk melakukan load data obat dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */

boolean loadObatPenyakit(const char* filename, ListObatPenyakit* dataObatPenyakit);
/* Fungsi untuk melakukan load data obat penyakit dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */