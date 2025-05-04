#ifndef HELPERS_H
#define HELPERS_H

#include "struct.h"

boolean loadDataUser(const char* filename, ListUser* dataUser);

boolean expandUserBuffer(ListUser* dataUser);

void setString(String* str, const char* token);

char* strTokenize(char* str, const char* pemisah);

void createUser(user* u);

void loadPenyakit(const char* filename, ListPenyakit* dataPenyakit);

void loadObat(const char* filename, ListObat* dataObat);

void loadObatPenyakit(const char* filename, ListObatPenyakit* dataObatPenyakit);

void mergeID(ListUser* DataUser, int left, int mid, int right, boolean Ascending);

void mergeSortID(ListUser* DataUser, int left, int right, boolean Ascending);
#endif

