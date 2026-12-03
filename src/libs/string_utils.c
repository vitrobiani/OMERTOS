#include "string_utils.h"
#include <stdint.h>

uint32_t string_length(char* str) {
    uint32_t count = 0;
    if (!str) {
        return count;
    }
    char cur = str[count];
    while (cur != '\0') {
        count++;
        cur = str[count];
    }
    return count;
}

void string_cat(char* str1, char* str2) {
    if (!str1 || !str2) return; 
    uint32_t str1_len = string_length(str1);
    uint32_t str2_len = string_length(str2);
    for (uint32_t i = 0; i < str2_len; i++) {
        str1[str1_len + i] = str2[i];
    }
    str1[str1_len + str2_len] = '\0';
}

void string_append(char* str, char c) {
    if (!str) return; 
    uint32_t str_len = string_length(str);
    str[str_len] = c;
    str[str_len+1] = '\0';
}


