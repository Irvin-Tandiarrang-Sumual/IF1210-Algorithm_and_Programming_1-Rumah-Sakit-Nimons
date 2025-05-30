#ifndef ADT_MAP_DOKTER_QUEUE_H
#define ADT_MAP_DOKTER_QUEUE_H

#include "boolean.h"
#include "struct.h"

// ADTs
#include "ADT_linked_list_queue.h"
#include "ADT_list_dinamik.h"
#include "ADT_map_penyakit_handler.h"
#include "ADT_matrix_denah.h"
#include "ADT_obat.h"
#include "ADT_pengobatan.h"
#include "ADT_penyakit.h"
#include "ADT_stack_perut.h"
#include "ADT_string.h"
#include "ADT_user.h"
#include "ADT_user_algorithm.h"

// fitur utama
#include "MAIN_antrean.h"
#include "MAIN_auth.h"
#include "MAIN_denah.h"
#include "MAIN_end.h"
#include "MAIN_menu.h"
#include "MAIN_minum.h"
#include "MAIN_pengobatan.h"
#include "MAIN_user.h"

// assist
#include "UTIL_display.h"
#include "UTIL_file_handler.h"
#include "UTIL_validator.h"

int hashDokterKeQueue(int kapasitas, int idDokter);
/* Fungsi hash untuk menentukan indeks penyimpanan berdasarkan idDokter dan kapasitas hash map */

boolean insertHashMapDokterKeQueue(HashMapDokterQueue* map, int idDokter, queuePasien antrean);
/* Menambahkan antrean pasien ke dalam hash map berdasarkan idDokter 
   Mengembalikan true jika berhasil, false jika terjadi tabrakan tanpa penanganan */

queuePasien* getHashMapDokterKeQueue(HashMapDokterQueue* map, int idDokter);
/* Mengambil pointer ke antrean pasien berdasarkan idDokter dari hash map
   Mengembalikan NULL jika tidak ditemukan */

void createHashMapDokterKeQueue(HashMapDokterQueue* map, int kapasitas);
/* Menginisialisasi hash map dengan kapasitas tertentu dan mengatur seluruh elemen menjadi kosong */

void freeHashMapDokterKeQueue(HashMapDokterQueue* map);
/* Membebaskan semua memori yang digunakan oleh hash map dokter-ke-antrean */

boolean isDokterInHashMap(HashMapDokterQueue* map, int idDokter);
/* mengecek apakah dokter dengan id tertentu sudah ada di hashmap atau belum*/
#endif
