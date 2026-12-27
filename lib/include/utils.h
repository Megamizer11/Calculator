#ifndef CALC_UTILS
#define CALC_UTILS

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define RAISE_ERROR(condition, message, ...) { \
    if (condition) { printf(message, ##__VA_ARGS__); exit(EXIT_FAILURE); } \
}

#define ASSERT_NON_NULL(var) if (var == NULL) { printf("variable " #var " is NULL"); exit(EXIT_FAILURE); }


// void raiseError(bool condition, const char* message) {
//     if (condition) {
//         printf(message);
//         exit(EXIT_FAILURE);
//     }
// }

char* repeatedString(int size, char ch) {
    char* str = malloc(size + 1);
    ASSERT_NON_NULL(str);

    memset(str, (unsigned char)ch, size);
    str[size] = '\0';
    return str;
}

void concatenate(char** old, const char* extra) {  // old - динамическая строка
    ASSERT_NON_NULL(old)
    ASSERT_NON_NULL(extra)
    int oldLen = strlen(*old);
    int extraLen = strlen(extra);
    char* temp = realloc(*old, oldLen + extraLen + 1);
    ASSERT_NON_NULL(temp)
    *old = temp;
    // strcat(old, extra);
    memcpy(temp + oldLen, extra, extraLen + 1);
}

#endif