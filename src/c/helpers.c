#include "../header/struct.h"
#include "../header/helpers.h"
#include <stdlib.h>
#include <stdio.h>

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

void setString(String* str, const char* token){
    // Kalo udah pernah di-set, kosongin dulu
    if (str->data != NULL){
        free(str->data);
    }

    str->length = strlen(token);
    str->data = malloc((str->length + 1) * sizeof(char));
    // Kalo berhasil malloc
    if (str->data != NULL)
    {
        strcpy(str->data, token);
    }
}

char* strTokenize(char* str, const char* pemisah){
    static char* buffer = NULL; // Inisialisasi string dengan NULL
    if (str != NULL){
        buffer = str;
    }

    if (buffer == NULL){
        return NULL;
    }

    // Skip pemisah yg di awal
    while (*buffer && strchr(pemisah, *buffer)){
        buffer++;
    }

    if (*buffer == '\0'){
        return NULL;
    }

    char* start = buffer;

    // Find the next delimiter
    while (*buffer && !strchr(pemisah, *buffer)){
        buffer++;
    }

    if (*buffer){
        *buffer = '\0';
        buffer++;
    }
    else{
        buffer = NULL;
    }
    return start;
}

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

boolean loadPenyakit(const char* filename, ListPenyakit* dataPenyakit);

boolean loadObat(const char* filename, ListObat* dataObat);

boolean loadObatPenyakit(const char* filename, ListObatPenyakit* dataObatPenyakit);

void mergeID(ListUser* DataUser, int left, int mid, int right, boolean ascending){
    // Nentuin size masing-masing sublist
    int leftSub = mid - left + 1;
    int rightSub = right - mid;

    // Mindahin dari list utama ke bagian kiri maupun kanan
    user* leftUser = malloc (leftSub* sizeof(user));
    user* rightUser = malloc (rightSub* sizeof(user));

    for (int i = 0; i < leftSub; i++){
        leftUser[i] = DataUser->buffer[left + i];
    }

    for (int i = 0; i < rightSub; i++){
        rightUser[i] = DataUser->buffer[mid + 1 + i];
    }

    // Merge listnya kembali
    int i = 0;
    int j = 0;
    int k = left;

    // Masukkan balik ke list awal
    while (i < leftSub && j < rightSub){
        if (ascending) {
            if (leftUser[i].id <= rightUser[j].id){
                DataUser->buffer[k] = leftUser[i];
                i++;
            } else {
                DataUser->buffer[k] = rightUser[j];
                j++;
            }
        } else{
            if (leftUser[i].id >= rightUser[j].id) {
                DataUser->buffer[k] = leftUser[i];
                i++;
            } else {
                DataUser->buffer[k] = rightUser[j];
                j++;
            }
        }
        k++;
    }

    // Masukkan sisanya
    while (i < leftSub){
        DataUser->buffer[k] = leftUser[i];
        i++;
        k++;
    }

    while (j < rightSub){
        DataUser->buffer[k] = rightUser[j];
        j++;
        k++;
    }

    // Free biar ga memmory leak;
    free(leftUser);
    free(rightUser);
}

void mergeSortID(ListUser* DataUser, int left, int right, boolean ascending){
    // Recursive
    if (left < right){
        int mid = (left + right) / 2;
        mergeSortID(DataUser, left, mid, ascending); // kiri
        mergeSortID(DataUser, mid + 1, right, ascending); // kanan
        mergeID(DataUser, left, mid, right, ascending);
    }
}

char toLower(char c){
    if (c >= 'A' && c <= 'Z'){
        return c + 32; // 32 -> selisih upper sm lower case
    } else {
        return c;
    }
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

void mergeString(ListUser* DataUser, int left, int mid, int right, boolean ascending, char* field){
    // Nentuin size masing-masing sublist
    int leftSub = mid - left + 1;
    int rightSub = right - mid;

    // Mindahin dari list utama ke bagian kiri maupun kanan
    user *leftUser = malloc (leftSub * sizeof(user));
    user *rightUser = malloc (rightSub * sizeof(user));

    for (int i = 0; i < leftSub; i++){
        leftUser[i] = DataUser->buffer[left + i];
    }

    for (int i = 0; i < rightSub; i++){
        rightUser[i] = DataUser->buffer[mid + 1 + i];
    }

    // Merge listnya kembali
    int i = 0;
    int j = 0;
    int k = left;

    // Masukkan balik ke list awal
    while (i < leftSub && j < rightSub){
        // Cek dulu mau berdasarkan username atau role atau riwayat_penyakit
        String fromLeft;
        String fromRight;
        if (strcmp(field, "username") == 0){
            fromLeft = leftUser[i].username;
            fromRight = rightUser[j].username;
        } else if (strcmp(field, "role") == 0){
            fromLeft = leftUser[i].role;
            fromRight = rightUser[j].role;
        } else if (strcmp(field, "riwayat_penyakit") == 0){
            fromLeft = leftUser[i].riwayat_penyakit;
            fromRight = rightUser[j].riwayat_penyakit;
        } else {
            return;
        }

        // Nentuin mau menarik atau menurun
        if (ascending){
            if (compareInSensitive(fromLeft, fromRight) <= 0){
                DataUser->buffer[k] = leftUser[i];
                i++;
            } else {
                DataUser->buffer[k] = rightUser[j];
                j++;
            }
        } else {
            if (compareInSensitive(fromLeft, fromRight) >= 0){
                DataUser->buffer[k] = leftUser[i];
                i++;
            } else {
                DataUser->buffer[k] = rightUser[j];
                j++;
            }
        }
        k++;
    }

    while (i < leftSub){
        DataUser->buffer[k] = leftUser[i];
        i++;
        k++;
    }

    while (j < rightSub){
        DataUser->buffer[k] = rightUser[j];
        j++;
        k++;
    }

    // Masukkan sisanya
    free (leftUser);
    free (rightUser);

}

void mergeSortString(ListUser* DataUser, int left, int right, boolean ascending, char* field){
    // Recursive
    if (left < right){
        int mid = (left + right) / 2;
        mergeSortString(DataUser, left, mid, ascending, field); // kiri
        mergeSortString(DataUser, mid + 1, right, ascending, field); // kanan
        mergeString(DataUser, left, mid, right, ascending, field);
    }
}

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

String runLengthEncoding(String word){
    if (word.length == 0) {
        String empty = {0, NULL};
        return empty;
    }
    // Maksimal 2 digit
    String temp;
    temp.data = malloc(((word.length * 3) + 1) * sizeof(char));

    int enIdx = 0;
    int count = 1;
    for (int i = 1; i < word.length; i++){
        // Hitung kalo ketemu huruf yang sama
        if (word.data[i - 1] == word.data[i]){
            count ++;
        }
        else{
            // store resultnya dulu
            if (count > 1){ // Case 2 digit
                if (count >= 10){
                    temp.data[enIdx] = (count / 10) + '0';
                    enIdx ++;
                }
                temp.data[enIdx] = (count % 10) + '0';
                enIdx++;
            }
            temp.data[enIdx] = word.data[i - 1];
            enIdx++;
            count = 1; // resetting
        }
    }
    // Final char
    if (count > 1){ // Case 2 digit
        if (count >= 10){
            temp.data[enIdx] = (count / 10) + '0';
            enIdx ++;
        }
        temp.data[enIdx] = (count % 10) + '0';
        enIdx++;
    }
    temp.data[enIdx] = word.data[word.length - 1];
    enIdx ++;
    temp.data[enIdx] = '\0';

    // Copying to compress the size fitted perfectly
    String encoded = {0, NULL};
    setString(&encoded, temp.data);
    free(temp.data);

    // Free temp
    return encoded;
}

int binarySearchID(user* DataUser, int left, int right, int target){
    while (left <= right){
        int mid = (left + right) / 2;
        if (DataUser[mid].id == target){
            return mid; // Found
        } else if (DataUser[mid].id > target){
            right = mid - 1; // Cari di sebelah kiri
        } else {
            left = mid + 1; // Cari di sebelah kanan
        }
     }
     return -1;
}

int binarySearchString(user* DataUser, int left, int right, String target, char* field){
    while (left <= right){
        int mid = (left + right) / 2;

        int compareResult = 0;

        // Compare sesuai field
        if (strcmp(field, "username") == 0){
            compareResult = compareInSensitive(DataUser[mid].username, target);
            } else if (strcmp(field, "riwayat_penyakit") == 0) {
                compareResult = compareInSensitive(DataUser[mid].riwayat_penyakit, target);
            }

        // Nentuin apakah ketemu atau ga
        if (compareResult == 0){
            return mid;
        } else if(compareResult < 0){
            // Cari di sebelah kiri
            right = mid - 1;
        } else {
            // Cari di sebelah kanan
            left = mid + 1;
        }
    }
    return -1; // Not found
}

int randomIDGenerator(ListUser* DataUser){
    // Sort dulu
    mergeSortID(DataUser, 0, DataUser->nEff - 1,TRUE);
    /*Menghasilkan ID random yang belum terdaftar*/
    int min = 1000000;
    int max = 9999999;
    int random;
    do{
        random = min + rand() % (max - min + 1);
    } while ((binarySearchID(DataUser->buffer, 0, DataUser->nEff - 1, random) != -1));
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

void readString(String* str) {
    char buffer[256]; // Buffer sementara untuk menampung input dari pengguna

    fgets(buffer, sizeof(buffer), stdin); // Membaca input termasuk spasi hingga newline

    // Menghapus karakter newline (\n) jika ada
    size_t len = strlen(buffer); // Hitung panjang string
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0'; // Ganti newline dengan null terminator
    }

    setString(str, buffer); // Simpan hasil input ke variabel String (dengan malloc)
}


void freeString(String* str) {
    if (str->data != NULL) {    // Cek apakah pointer data tidak kosong
        free(str->data);        // Dealokasikan memori string
        str->data = NULL;       // Set pointer ke NULL agar aman
        str->length = 0;        // Reset panjang string jadi nol
    }
}


boolean isStringEqual(String a, String b) {
    if (a.length != b.length) return FALSE;      // Kalau panjang beda, pasti tidak sama
    return strcmp(a.data, b.data) == 0;          // Bandingkan isi string, return TRUE jika sama
}

void save_user_data(ListUser* DataUser)
{
    // Membuka file user.csv di direktori yang sesuai untuk ditulisi (mode "w" akan menimpa file lama)
    FILE *f = fopen("src/file/datafile/user.csv", "w");

    // Jika file gagal dibuka, tampilkan pesan kesalahan dan keluar dari fungsi
    if (f == NULL) {
        printf("Gagal membuka file untuk menyimpan data.\n");
        return;
    }

    // Melakukan iterasi terhadap seluruh elemen dalam buffer user
    for (int i = 0; i < DataUser->nEff; i++) {
        user u = DataUser->buffer[i]; // Mengambil user ke-i dari buffer

        // Menuliskan data user ke dalam file dalam format CSV
        fprintf(f, "%d,%s,%s,%s,%s,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",
            u.id,                    // ID user
            u.username.data,        // Username
            u.password.data,        // Password
            u.role.data,            // Role (misal: pasien, dokter, manajer)
            u.kode_unik.data,       // Kode unik identifikasi user
            u.health.tensi,         // Tekanan darah (tensi)
            u.health.suhu,          // Suhu tubuh
            u.health.nadi,          // Detak jantung
            u.health.pernapasan,    // Frekuensi pernapasan
            u.health.keseimbangan,  // Indikator keseimbangan tubuh
            u.health.keluhan,       // Jumlah keluhan
            u.health.respirasi,     // Kondisi sistem pernapasan
            u.health.imun,          // Indeks imunitas
            u.health.kulit,         // Kondisi kulit
            u.health.pencernaan,    // Sistem pencernaan
            u.health.mental,        // Kesehatan mental
            u.health.fisik          // Kesehatan fisik
        );
    }

    // Menutup file setelah semua data selesai ditulis
    fclose(f);

    // Memberi tahu user bahwa proses penyimpanan berhasil
    printf("Data user berhasil disimpan ke file user.csv.\n");
}