#ifndef ALGORITHM_H
#define ALGORITHM_H

#include "creator.h"
#include "display.h"
#include "file_handler.h"
#include "list_dinamik.h"
#include "map_dokter_queue.h"
#include "map_penyakit_handler.h"
#include "matrix_denah.h"
#include "queue.h"
#include "pengobatan_handler.h"
#include "string_handler.h"
#include "struct.h"
#include "validator.h"
#include "stack_perut.h"
void mergeID(ListUser* DataUser, int left, int mid, int right, boolean ascending);
/* Fungsi untuk melakukan merge berdasarkan ID */

void mergeSortID(ListUser* DataUser, int left, int right, boolean ascending);
/* Fungsi untuk melakukan merge sort berdasarkan ID */

void mergeString(ListUser* DataUser, int left, int mid, int right, boolean ascending, char* field);
/* Fungsi untuk melakukan merge berdasarkan string berdasarkan username, role, maupun riwayat penyakit */

void mergeSortString(ListUser* DataUser, int left, int right, boolean ascending, char* field);
/* Fungsi untuk melakukan merge berdasarkan string berdasarkan username, role, maupun riwayat penyakit */

int binarySearchID(user* DataUser, int left, int right, int target);
/* Melakukan binarysearch berdasarkan id, return -1 jika not found*/

int binarySearchString(user* DataUser, int left, int right, String target, char* field);
/* Melakukan binarysearch berdasarkan username riwayat penyakit, return -1 jika not found*/

int sortBasedOn(ListUser* DataUser,int choice, int order, char* role);
/* Melakukan sort berdasarkan pilihan dan urutan tertentu*/

void mergePengobatanByID(ListPengobatan* dataPengobatan, int left, int mid, int right);
/* Fungsi untuk melakukan merge berdasarkan ID pemilik obat */

void mergeSortPengobatanByID(ListPengobatan* dataPengobatan, int left, int right);
/* Fungsi untuk melakukan merge sort berdasarkan ID pemilik obat */

int binarySearchPengobatanByID(pengobatan* dataPengobatan, int left, int right, int target);
/* Fungsi untuk melakukan binarysearch berdasarkan id pemilik, return -1 jika not found*/

void mergeMapPenyakitByID(ListMapPenyakitObat* dataMapPenyakit, int left, int mid, int right);
/* Fungsi untuk melakukan merge berdasarkan ID penyakit */

void mergeSortMapPenyakitByID(ListMapPenyakitObat* dataMapPenyakit, int left, int right);
/* Fungsi untuk melakukan merge sort berdasarkan ID penyakit*/

int binarySearchPenyakitID(ListMapPenyakitObat* maps, int left, int right, int target);
/* Fungsi untuk mencari map penyakit dengan id tertentu di list maps*/

void mergeObatByID(ListObat* dataObat, int left, int mid, int right);

void mergeSortObatByID(ListObat* dataObat, int left, int right);

int binarySearchObatByID(ListObat* dataObat, int left, int right, int target);

void mergePenyakitByID(ListPenyakit* dataPenyakit, int left, int mid, int right);

void mergeSortPenyakitByID(ListPenyakit* dataPenyakit, int left, int right);

int binarySearchPenyakitByID(ListPenyakit* dataPenyakit, int left, int right, int target);

void mergeStringPenyakit(ListPenyakit* dataPenyakit, int left, int mid, int right);

void mergeSortStringPenyakit(ListPenyakit* dataPenyakit, int left, int right);

int binarySearchStringPenyakit(penyakit* data, int left, int right, String target);
#endif