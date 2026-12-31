
// 0x00545b7d CEverQuest::CopyFirstWord


#include <ctype.h>  // isspace (the real C runtime header)
#include "CEverQuest.h"
int CEverQuest::CopyFirstWord(char* src, char* dest)   // 0x00545b7d
{
    int count = 0;
    if (!isspace((unsigned char)*src)) {  // 0x005c85cc
        int offset = (int)dest - (int)src;
        do {
            *(char*)(offset + (int)src) = *src;
            count++;
            src++;
        } while (!isspace((unsigned char)*src));  // 0x005c85cc
    }
    dest[count] = 0;
    return (int)dest;
}
