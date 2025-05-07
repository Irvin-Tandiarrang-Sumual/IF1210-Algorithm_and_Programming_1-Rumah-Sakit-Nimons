#ifndef HELPERS_H
#define HELPERS_H

#include "struct.h"

boolean loadDataUser(const char* filename, ListUser* dataUser);
/* Fungsi untuk melakukan load data user dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */
boolean expandUserBuffer(ListUser* dataUser);
/* Fungsi untuk melakukan pemindahan ListUser ke suatu List 
yang berukuran lebih besar TRUE -> Sukses, FALSE -> Gagal */

void setString(String* str, const char* token);
/* Fungsi untuk membuat suatu String sesuai dengan token */

char* strTokenize(char* str, const char* pemisah);
/* strtok buatan sendiri */

void createUser(user* u);
/* membuat suatu user baru, di mana semua spesifikasinya dibuat default */

boolean loadPenyakit(const char* filename, ListPenyakit* dataPenyakit);
/* Fungsi untuk melakukan load data penyakit dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */

boolean loadObat(const char* filename, ListObat* dataObat);
/* Fungsi untuk melakukan load data obat dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */

boolean loadObatPenyakit(const char* filename, ListObatPenyakit* dataObatPenyakit);
/* Fungsi untuk melakukan load data obat penyakit dari file ke suatu List
TRUE -> Sukses, FALSE -> Gagal */

void mergeID(ListUser* DataUser, int left, int mid, int right, boolean ascending);
/* Fungsi untuk melakukan merge berdasarkan ID */

void mergeSortID(ListUser* DataUser, int left, int right, boolean ascending);
/* Fungsi untuk melakukan merge sort berdasarkan ID */

char toLower(char c);
/* Fungsi untuk membuat suatu char menjadi lowercase */

int compareInSensitive(String a, String b);
/* Fungsi untuk melakukan perbandingan String yang case-insensitive*/

void mergeString(ListUser* DataUser, int left, int mid, int right, boolean ascending, char* field);
/* Fungsi untuk melakukan merge berdasarkan string berdasarkan username, role, maupun riwayat penyakit */

void mergeSortString(ListUser* DataUser, int left, int right, boolean ascending, char* field);
/* Fungsi untuk melakukan merge berdasarkan string berdasarkan username, role, maupun riwayat penyakit */

boolean validateUsernameSyntax(String username);
/* Fungsi untuk memvalidasi syntax username
username valid terdiri hanya dari huruf kecil dan huruf besar */

boolean validatePasswordSyntax(String password);
/* Fungsi untuk memvalidasi syntax username
username password terdiri hanya dari huruf kecil dan huruf besar */

String runLengthEncoding(String word);
/* Fungsi untuk melakukan run length encoding dan menghasilkan suatu kode unik*/

int binarySearchID(user* DataUser, int left, int right, int target);
/* Melakukan binarysearch berdasarkan id, return -1 jika not found*/

int binarySearchString(user* DataUser, int left, int right, String target, char* field);
/* Melakukan binarysearch berdasarkan username riwayat penyakit, return -1 jika not found*/

int randomIDGenerator(ListUser* DataUser);
/* Mengembalikan angka random 7 digit sebagai id*/

int cekRole(ListUser* DataUser, int indeks);
/* Mengembalikan role dalam bentuk angka,
0(bukan siapa-siapa), 1(manager), 2(dokter), 3(pasien)*/

void readString(String* str);
// Fungsi untuk membaca input string dari user (termasuk spasi) dan menyimpannya ke dalam struct String (dengan alokasi dinamis)

void freeString(String* str);
// Fungsi untuk menghapus atau membebaskan memori dari string yang sudah dialokasikan sebelumnya agar tidak terjadi memory leak

boolean isStringEqual(String a, String b);
// Fungsi untuk membandingkan apakah dua objek String memiliki isi yang sama (mengembalikan TRUE jika sama, FALSE jika tidak)

void saveUserDataToCSV(ListUser* DataUser);
// Fungsi untuk menyimpan data user ke file "user.csv"
#endif