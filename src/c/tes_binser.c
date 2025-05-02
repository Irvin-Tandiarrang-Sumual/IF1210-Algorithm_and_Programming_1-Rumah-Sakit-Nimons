#include <string.h>
#include <stdio.h>




typedef struct {
   int id;
   char username[50];  
   char password[50];
   char role[20];
   char riwayat_penyakit[100];
   // ... 
   
} pasien;

// strcmp case insensitive
int strcmpIgCase(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        char c1 = *s1;
        char c2 = *s2;
        if (c1 >= 'A' && c1 <= 'Z') c1 += 32; 
        if (c2 >= 'A' && c2 <= 'Z') c2 += 32;  

        if (c1 != c2) return c1 - c2;
        s1++;
        s2++;
    }
    return *s1 - *s2;  // jika satu string lebih panjang dr yang lain
}

// binary search return id, -1 kalo gak ketemu
// arr = array pasien
// size = size array pasien
// target = username yang dicari
int binarysearch_pasien(pasien arr[], int size, const char *target){
    int left = 0;
    int right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmpIgCase(target, arr[mid].username);
        if (cmp == 0){
            return mid; 
        } else if (cmp < 0) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    return -1; //kasus gak ketemu
}

// Tester
int main() {
    pasien patients[] = {
        {1, "alice", "pass123", "user", "None"},
        {2, "bob", "pass456", "user", "Diabetes"},
        {3, "charlie", "pass789", "admin", "Hypertension" },
        {4, "dave", "pass101", "user", "Asthma"},
        {5, "eve", "pass202", "admin", "None"}
    };
    const char *a= "CharlIE";
    int patientCount = sizeof(patients) / sizeof(patients[0]);
    
    printf("%d", binarysearch_pasien(patients, patientCount, a));
    return 0;
}