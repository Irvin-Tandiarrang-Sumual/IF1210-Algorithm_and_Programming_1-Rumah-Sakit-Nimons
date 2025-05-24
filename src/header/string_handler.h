#ifndef STRING_HANDLER_H
#define STRING_HANDLER_H

#include "algorithm.h"
#include "creator.h"
#include "display.h"
#include "file_handler.h"
#include "list_dinamik.h"
#include "map_dokter_queue.h"
#include "map_penyakit_handler.h"
#include "matrix_denah.h"
#include "pengobatan_handler.h"
#include "queue.h"
#include "struct.h"
#include "validator.h"
#include "stack_perut.h"
void freeString(String* str);
/* Membebaskan String agar tidak mengakibatkan memmory leak*/

void createString(String* str);
/* Fungsi deklarasi suatu String dengan str.data = NULL & str.length = 0 */

void getString(String* str);
/* Meminta input dalam bentuk string*/

void setString(String* str, const char* token);
/* Fungsi untuk membuat suatu String sesuai dengan token */

void stripNewLine(char* s);
#endif