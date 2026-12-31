
// 0x00545aae CEverQuest_GrabFirstWord
#include <ctype.h>  // isspace (the real C runtime header)
#include "CEverQuest.h"
char* CEverQuest::GrabFirstWord(char* src, char* dest)   // 0x00545aae
{
    char delim = ' ';
    while (isspace((unsigned char)*src))  // 0x005c85cc
        src++;
    char firstChar = *src;
    if (firstChar == '\'' || firstChar == '"') {
        delim = firstChar;
        src++;
    }
    firstChar = *src;
    while (firstChar != 0) {
        if (firstChar == delim) { src++; break; }
        if (firstChar == 0x12) break;
        *dest++ = firstChar;
        src++;
        firstChar = *src;
    }
    *dest = 0;
    while (isspace((unsigned char)*src))  // 0x005c85cc
        src++;
    return src;
}
