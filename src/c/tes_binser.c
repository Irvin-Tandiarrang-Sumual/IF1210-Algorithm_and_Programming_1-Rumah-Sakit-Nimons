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


int strcmpIgCase(const String *str1, const String *str2) {
    const char* s1 = str1->data;
    const char* s2 = str2->data;
    while (*s1 && *s2) {
        char c1 = *s1;
        char c2 = *s2;
        if (c1 >= 'A' && c1 <= 'Z'){
            c1 += 32; 
        }
        if (c2 >= 'A' && c2 <= 'Z'){
            c2 += 32;
        }  
        if (c1 != c2) return c1 - c2;
        s1++;
        s2++;
    }
    return *s1 - *s2;  // jika satu string lebih panjang dr yang lain
}

bool binarysearch_pasien(user arr[], int size, const String *target){
    int left = 0;
    int right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmpIgCase(target, &arr[mid].username);
        if (cmp == 0){
            return TRUE; 
        } else if (cmp < 0) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    return FALSE; //kasus gak ketemu
}

// Tester
int main() {
    user patients[] = {
        {1, {5, "alice"}, {8, "pass123"}},  // Initialize other fields as needed
        {2, {3, "bob"}, {8, "pass456"}},
        {3, {7, "charlie"}, {8, "pass789"}}
    };
    int patientCount = sizeof(patients) / sizeof(patients[0]);

    String target = {5, "bob"};  // Case-insensitive search
    int index = binarysearch_pasien(patients, patientCount, &target);
    printf("Found at index: %d\n", index);  // Output: 0 (for "alice")
}