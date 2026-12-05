#ifndef STRINGUTILS
#define STRINGUTILS
#include <stdint.h>

uint32_t string_length(char* str);
void string_cat(char* str1, char* str2);
void string_append(char* str, char c);

#endif // !STRINGUTILS
