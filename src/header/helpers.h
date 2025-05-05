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

void mergeID(ListUser* DataUser, int left, int mid, int right, boolean ascending);

void mergeSortID(ListUser* DataUser, int left, int right, boolean ascending);

char toLower(char c);

int compareInSensitive(String a, String b);

void mergeString(ListUser* DataUser, int left, int mid, int right, boolean ascending, char* field);

void mergeSortString(ListUser* DataUser, int left, int right, boolean ascending, char* field);

boolean validateUsernameSyntax(String username);

boolean validatePasswordSyntax(String password);

String runLengthEncoding(String word);

boolean binarySearchID(user* DataUser, int left, int right, int target);

boolean binarySearchString(user* DataUser, int left, int right, String target, char* field);
#endif

