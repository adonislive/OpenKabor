
// 0x00545b0f CEverQuest_GrabFirstWord2
// Same shape as 0x00545aae (solved): write through the dest PARAMETER directly --
// no local cursor copy -- so the null test sinks into the latch (test al,al / jne).
#include <ctype.h>  // isspace (the real C runtime header)
#include "CEverQuest.h"
char* CEverQuest::GrabFirstWord2(char* src, char* dest, int maxLength)   // 0x00545b0f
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
    int i = 0;
    while (firstChar != 0) {
        if (firstChar == delim) { src++; break; }
        if (firstChar == 0x12) break;
        *dest++ = firstChar;
        src++;
        i++;
        if (i >= maxLength - 1) break;
        firstChar = *src;
    }
    *dest = 0;
    while (isspace((unsigned char)*src))  // 0x005c85cc
        src++;
    return src;
}
