#include <stdlib.h>
#include <stdio.h>
#include "string_handler.h"

void createString(String* str) {
    str->data = NULL;
    str->length = 0;
}

void getString(String* str) {
    char input[MAX_STRING];
    scanf("%511s", input);
    createString(str);
    setString(str, input);
}

void freeString(String* str){
    if (str != NULL && str -> data != NULL){
        free(str->data);
        str->data = NULL;
        str->length = 0;
    }
}

void setString(String* str, const char* token){
    // Kalo udah pernah di-set, kosongin dulu
    if (str->data != NULL){
        free(str->data);
        str->data = NULL;
    }

    if (token == NULL) { // ga jadi ngestore apa-apa
        str->length = 0;
        str->data = NULL;
        return;
    }

    str->length = strlen(token);
    str->data = malloc((str->length + 1) * sizeof(char));
    // Kalo berhasil malloc
    if (str->data != NULL)
    {
        strcpy(str->data, token);
    }
}

void stripNewLine(char* str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[len - 1] = '\0';
        len--;
    }
}