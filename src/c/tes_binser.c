#include <string.h>
#include <stdio.h>
#include <stdbool.h>

#define boolean unsigned char
#define TRUE 1
#define FALSE 0

typedef struct
{
    int length;
    char* data;
}String;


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

void to_lower(String str){
    for (int i = 0; i < str.length; i++) {
        char c = str.data[i];
        if (c >= 'A' && c <= 'Z') { // Jika c itu huruf besar
            str.data[i] = c + ('a' - 'A'); // Ubah jd huruf kecil
        }
    }
}


// Binser buat int field
typedef int (*IntFieldGetter)(const user*);

int get_id(const user* u) {
    return u->id;
}

bool binary_search_int_field(
    user arr[], 
    int size, 
    int target,
    IntFieldGetter get_field
) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        int value = get_field(&arr[mid]);
        if (target == value) return TRUE;
        else if (target < value) right = mid - 1;
        else left = mid + 1;
    }

    return FALSE;
}



// Function Binary Search buat String field
typedef String* (*StringFieldGetter)(const user*);

String* get_username(const user* user) {
    return (String*)&user->username;  
}

String* get_penyakit(const user* user) {
    return (String*)&user->riwayat_penyakit;
}

bool string_binary_search_field(
    user arr[], 
    int size, 
    const String* target,
    StringFieldGetter get_field
) {
    int left = 0;
    int right = size - 1;

    char target_buf[256]; //asumsi maks buffer
    strncpy(target_buf, target->data, target->length);
    target_buf[target->length] = '\0';
    for (int i = 0; i < target->length; ++i)
        if (target_buf[i] >= 'A' && target_buf[i] <= 'Z')
            target_buf[i] += 'a' - 'A';

    while (left <= right) {
        int mid = left + (right - left) / 2;
        String* field = get_field(&arr[mid]);

        //lower case
        char field_buf[256];
        strncpy(field_buf, field->data, field->length);
        field_buf[field->length] = '\0';
        for (int i = 0; i < field->length; ++i)
            if (field_buf[i] >= 'A' && field_buf[i] <= 'Z')
                field_buf[i] += 'a' - 'A';

        int cmp = strcmp(target_buf, field_buf);
        if (cmp == 0) return TRUE;
        else if (cmp < 0) right = mid - 1;
        else left = mid + 1;
    }
    return FALSE;
}

// Tester
int main() {
    // Initialize test data (sorted by username and penyakit)
    user test_users[] = {
        {1, {5, "alice"}, {8, "pass123"}, {4, "user"}, {8, "None"}},
        {2, {3, "bob"}, {8, "pass456"}, {4, "user"}, {9, "Diabetes"}},
        {3, {7, "charlie"}, {8, "pass789"}, {5, "admin"},{13, "Hypertension"}},
        {4, {4, "dave"}, {8, "pass101"}, {4, "user"}, {6, "Asthma"}}
    };
    int user_count = sizeof(test_users) / sizeof(test_users[0]);

    // Test 1: Search by username (case-insensitive)
    printf("=== Testing Username Search ===\n");
    String search_username = {3, "BoB"};  // Mixed case
    bool found_username = string_binary_search_field(
        test_users, 
        user_count, 
        &search_username,
        get_username
    );
    printf("Search for 'BoB': %s\n", found_username ? "FOUND" : "NOT FOUND");

    // Test 2: Search non-existent username
    String search_username2 = {5, "eve"};
    bool found_username2 = string_binary_search_field(
        test_users,
        user_count,
        &search_username2,
        get_username
    );
    printf("Search for 'eve': %s\n", found_username2 ? "FOUND" : "NOT FOUND");

    // Test 3: Search by penyakit (case-insensitive)
    printf("\n=== Testing Penyakit Search ===\n");
    String search_penyakit = {7, "DIABETES"};  // Uppercase
    bool found_penyakit = string_binary_search_field(
        test_users,
        user_count,
        &search_penyakit,
        get_penyakit
    );
    printf("Search for 'DIABETES': %s\n", found_penyakit ? "FOUND" : "NOT FOUND");

    // Test 4: Search non-existent penyakit
    String search_penyakit2 = {6, "Cancer"};
    bool found_penyakit2 = string_binary_search_field(
        test_users,
        user_count,
        &search_penyakit2,
        get_penyakit
    );
    printf("Search for 'Cancer': %s\n", found_penyakit2 ? "FOUND" : "NOT FOUND");

    return 0;
}