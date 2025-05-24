#include <stdlib.h>
#include <stdio.h>
#include "algorithm.h"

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
     return UNEXISTS;
}

int binarySearchString(user* DataUser, int left, int right, String target, char* field){
    // Precondition : Ascending Array
    while (left <= right){
        int mid = (left + right) / 2;

        int compareResult = 0;

        // Compare sesuai field
        if (strcmp(field, "username") == 0){
            compareResult = compareInSensitive(target, DataUser[mid].username);
            } else if (strcmp(field, "riwayat_penyakit") == 0) {
                compareResult = compareInSensitive(target, DataUser[mid].riwayat_penyakit);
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
    return UNEXISTS; // Not found
}

int sortBasedOn(ListUser* DataUser,int choice, int order, char* role){
    if(choice == 1 && order == 1){ // Berdasarkan ID dan menaik
        mergeSortID(DataUser, 0, DataUser->nEff - 1, TRUE);
        printf("\nMenampilkan %s dengan ID terurut ascending...\n", role);
    } else if (choice == 1 && order == 2){ // Berdasarkan ID dan menurun
        mergeSortID(DataUser, 0, DataUser->nEff - 1, FALSE);
        printf("\nMenampilkan %s dengan ID terurut descending...\n", role);     
    } else if (choice == 2 && order == 1) {// Berdasrkan Nama dan menaik
        mergeSortString(DataUser, 0, DataUser->nEff - 1, TRUE, "username");
        printf("\nMenampilkan %s dengan Nama terurut ascending...\n", role);
    } else { // Berdasarkan nama dan menurun
        mergeSortString(DataUser, 0, DataUser->nEff - 1, FALSE, "username");
        printf("\nMenampilkan %s dengan Nama terurut descending...\n", role);
    }    
}

void mergePengobatanByID(ListPengobatan* dataPengobatan, int left, int mid, int right){
    // Nentuin size masing-masing sublist
    int leftSub = mid - left + 1;
    int rightSub = right - mid;

    // Mindahin dari list utama ke bagian kiri maupun kanan
    pengobatan* leftArr = malloc(leftSub * sizeof(pengobatan));
    pengobatan* rightArr = malloc(rightSub * sizeof(pengobatan));

    for (int i = 0; i < leftSub; i++) {
        leftArr[i] = dataPengobatan->buffer[left + i];
    }

    for (int i = 0; i < rightSub; i++) {
        rightArr[i] = dataPengobatan->buffer[mid + 1 + i];
    }

    // Merge listnya kembali
    int i = 0;
    int j = 0;
    int k = left;

    // Masukkan balik ke list awal
    while (i < leftSub && j < rightSub){
        if (leftArr[i].idPemilik <= rightArr[j].idPemilik){
            dataPengobatan->buffer[k] = leftArr[i];
            i++;
        } else {
            dataPengobatan->buffer[k] = rightArr[j];
            j++;
        }
        k++;
    }

    // Masukkan sisanya
    while (i < leftSub){
        dataPengobatan->buffer[k] = leftArr[i];
        i++;
        k++;
    }

    while (j < rightSub){
        dataPengobatan->buffer[k] = rightArr[j];
        j++;
        k++;
    }

    // Free biar ga memmory leak;
    free(leftArr);
    free(rightArr);
}

void mergeSortPengobatanByID(ListPengobatan* dataPengobatan, int left, int right){
    // Recursive
    if (left < right){
        int mid = (left + right) / 2;
        mergeSortPengobatanByID(dataPengobatan, left, mid); // kiri
        mergeSortPengobatanByID(dataPengobatan, mid + 1, right); // kanan
        mergePengobatanByID(dataPengobatan, left, mid, right);
    }
}

int binarySearchPengobatanByID(pengobatan* dataPengobatan, int left, int right, int target){
    while (left <= right){
        int mid = (left + right) / 2;
        if (dataPengobatan[mid].idPemilik == target){
            return mid; // Found
        } else if (dataPengobatan[mid].idPemilik > target){
            right = mid - 1; // Cari di sebelah kiri
        } else {
            left = mid + 1; // Cari di sebelah kanan
        }
    }
    return UNEXISTS;
}

void mergeMapPenyakitByID(ListMapPenyakitObat* dataMapPenyakit, int left, int mid, int right){
    // Nentuin size masing-masing sublist
    int leftSub = mid - left + 1;
    int rightSub = right - mid;

    // Mindahin dari list utama ke bagian kiri maupun kanan
    PenyakitObatMap* leftArr = malloc(leftSub * sizeof(PenyakitObatMap));
    PenyakitObatMap* rightArr = malloc(rightSub * sizeof(PenyakitObatMap));

    for (int i = 0; i < leftSub; i++) {
        leftArr[i] = dataMapPenyakit->buffer[left + i];
    }

    for (int i = 0; i < rightSub; i++) {
        rightArr[i] = dataMapPenyakit->buffer[mid + 1 + i];
    }

    // Merge listnya kembali
    int i = 0;
    int j = 0;
    int k = left;

    // Masukkan balik ke list awal
    while (i < leftSub && j < rightSub){
        if (leftArr[i].penyakitID <= rightArr[j].penyakitID){
            dataMapPenyakit->buffer[k] = leftArr[i];
            i++;
        } else {
            dataMapPenyakit->buffer[k] = rightArr[j];
            j++;
        }
        k++;
    }

    // Masukkan sisanya
    while (i < leftSub){
        dataMapPenyakit->buffer[k] = leftArr[i];
        i++;
        k++;
    }

    while (j < rightSub){
        dataMapPenyakit->buffer[k] = rightArr[j];
        j++;
        k++;
    }

    // Free biar ga memory leak
    free(leftArr);
    free(rightArr);
}

void mergeSortMapPenyakitByID(ListMapPenyakitObat* dataMapPenyakit, int left, int right){
    // Recursive
    if (left < right){
        int mid = (left + right) / 2;
        mergeSortMapPenyakitByID(dataMapPenyakit, left, mid); // kiri
        mergeSortMapPenyakitByID(dataMapPenyakit, mid + 1, right); // kanan
        mergeMapPenyakitByID(dataMapPenyakit, left, mid, right); // gabungkan
    }
}

int binarySearchPenyakitID(ListMapPenyakitObat* maps, int left, int right, int target) {
    while (left <= right) {
        int mid = (left + right) / 2;
        if (maps->buffer[mid].penyakitID == target) {
            return mid; // Found
        } else if (maps->buffer[mid].penyakitID > target) {
            right = mid - 1; // Cari di kiri
        } else {
            left = mid + 1; // Cari di kanan
        }
    }
    return UNEXISTS; 
}

void mergeObatByID(ListObat* dataObat, int left, int mid, int right){
    // Nentuin size masing-masing sublist
    int leftSub = mid - left + 1;
    int rightSub = right - mid;

    // Mindahin dari list utama ke bagian kiri maupun kanan
    obat* leftArr = malloc(leftSub * sizeof(obat));
    obat* rightArr = malloc(rightSub * sizeof(obat));

    for (int i = 0; i < leftSub; i++) {
        leftArr[i] = dataObat->buffer[left + i];
    }

    for (int i = 0; i < rightSub; i++) {
        rightArr[i] = dataObat->buffer[mid + 1 + i];
    }

    // Merge listnya kembali
    int i = 0;
    int j = 0;
    int k = left;

    // Masukkan balik ke list awal
    while (i < leftSub && j < rightSub){
        if (leftArr[i].obat_id <= rightArr[j].obat_id){
            dataObat->buffer[k] = leftArr[i];
            i++;
        } else {
            dataObat->buffer[k] = rightArr[j];
            j++;
        }
        k++;
    }

    // Masukkan sisanya
    while (i < leftSub){
        dataObat->buffer[k++] = leftArr[i++];
    }

    while (j < rightSub){
        dataObat->buffer[k++] = rightArr[j++];
    }

    // Free biar ga memory leak
    free(leftArr);
    free(rightArr);
}

void mergeSortObatByID(ListObat* dataObat, int left, int right){
    // recursive
    if (left < right){
        int mid = (left + right) / 2;
        mergeSortObatByID(dataObat, left, mid);       // Kiri
        mergeSortObatByID(dataObat, mid + 1, right);   // Kanan
        mergeObatByID(dataObat, left, mid, right);   
    }
}

int binarySearchObatByID(ListObat* dataObat, int left, int right, int target){
    while (left <= right){
        int mid = (left + right) / 2;
        if (dataObat->buffer[mid].obat_id == target){
            return mid; // Found
        } else if (dataObat->buffer[mid].obat_id > target){
            right = mid - 1; // Kiri
        } else {
            left = mid + 1; // Kanan
        }
    }
    return UNEXISTS; 
}

void mergePenyakitByID(ListPenyakit* dataPenyakit, int left, int mid, int right){
    // Nentuin size masing-masing sublist
    int leftSub = mid - left + 1;
    int rightSub = right - mid;

    // Mindahin dari list utama ke bagian kiri maupun kanan
    penyakit* leftArr = malloc(leftSub * sizeof(penyakit));
    penyakit* rightArr = malloc(rightSub * sizeof(penyakit));

    for (int i = 0; i < leftSub; i++) {
        leftArr[i] = dataPenyakit->buffer[left + i];
    }

    for (int i = 0; i < rightSub; i++) {
        rightArr[i] = dataPenyakit->buffer[mid + 1 + i];
    }

    // Merge listnya kembali
    int i = 0;
    int j = 0;
    int k = left;

    // Masukkan balik ke list awal
    while (i < leftSub && j < rightSub){
        if (leftArr[i].id <= rightArr[j].id){
            dataPenyakit->buffer[k] = leftArr[i];
            i++;
        } else {
            dataPenyakit->buffer[k] = rightArr[j];
            j++;
        }
        k++;
    }

    // Masukkan sisanya
    while (i < leftSub){
        dataPenyakit->buffer[k++] = leftArr[i++];
    }

    while (j < rightSub){
        dataPenyakit->buffer[k++] = rightArr[j++];
    }

    // Free biar ga memory leak
    free(leftArr);
    free(rightArr);
}

void mergeSortPenyakitByID(ListPenyakit* dataPenyakit, int left, int right){
    // Recursive
    if (left < right){
        int mid = (left + right) / 2;
        mergeSortPenyakitByID(dataPenyakit, left, mid);       // Kiri
        mergeSortPenyakitByID(dataPenyakit, mid + 1, right);   // Kanan
        mergePenyakitByID(dataPenyakit, left, mid, right);    
    }
}

int binarySearchPenyakitByID(ListPenyakit* dataPenyakit, int left, int right, int target){
    while (left <= right){
        int mid = (left + right) / 2;
        if (dataPenyakit->buffer[mid].id == target){
            return mid; // Found
        } else if (dataPenyakit->buffer[mid].id > target){
            right = mid - 1; // Kiri
        } else {
            left = mid + 1; // Kanan
        }
    }
    return UNEXISTS; 
}




void mergeStringPenyakit(ListPenyakit* dataPenyakit, int left, int mid, int right) {
    // Tentukan size masing-masing sublist
    int leftSub = mid - left + 1;
    int rightSub = right - mid;

    // Pindahkan data ke list kiri dan kanan sementara
    penyakit* leftArr = malloc(leftSub * sizeof(penyakit));
    penyakit* rightArr = malloc(rightSub * sizeof(penyakit));

    for (int i = 0; i < leftSub; i++) {
        leftArr[i] = dataPenyakit->buffer[left + i];
    }
    for (int j = 0; j < rightSub; j++) {
        rightArr[j] = dataPenyakit->buffer[mid + 1 + j];
    }

    // Gabungkan kembali ke list utama
    int i = 0;
    int j = 0;
    int k = left;

    while (i < leftSub && j < rightSub) {
        if (compareInSensitive(leftArr[i].nama_penyakit, rightArr[j].nama_penyakit) <= 0) {
            dataPenyakit->buffer[k] = leftArr[i];
            i++;
        } else {
            dataPenyakit->buffer[k] = rightArr[j];
            j++;
        }
        k++;
    }

    // Salin sisa elemen jika masih ada
    while (i < leftSub) {
        dataPenyakit->buffer[k] = leftArr[i];
        i++;
        k++;
    }

    while (j < rightSub) {
        dataPenyakit->buffer[k] = rightArr[j];
        j++;
        k++;
    }

    free(leftArr);
    free(rightArr);
}


void mergeSortStringPenyakit(ListPenyakit* dataPenyakit, int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSortStringPenyakit(dataPenyakit, left, mid);       // kiri
        mergeSortStringPenyakit(dataPenyakit, mid + 1, right);  // kanan
        mergeStringPenyakit(dataPenyakit, left, mid, right);    // gabungkan
    }
}

int binarySearchStringPenyakit(penyakit* data, int left, int right, String target) {
    // Precondition: Array dalam urutan ascending berdasarkan nama_penyakit
    while (left <= right) {
        int mid = (left + right) / 2;

        int compareResult = compareInSensitive(target, data[mid].nama_penyakit);

        // Cek apakah ketemu
        if (compareResult == 0) {
            return mid;
        } else if (compareResult < 0) {
            // Cari di sebelah kiri
            right = mid - 1;
        } else {
            // Cari di sebelah kanan
            left = left + 1;
        }
    }

    return UNEXISTS; // Tidak ditemukan
}
