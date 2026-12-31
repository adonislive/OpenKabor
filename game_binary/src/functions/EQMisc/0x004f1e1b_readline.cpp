#include <stdio.h>  // fgetc (the real C runtime header)
#include "EQMisc.h"   // g_DelimiterPos

// 0x004f1e1b readline (PPC's readline(FILE*, char*): it reads one line with fgetc 0x005c9878, without its newline, and resets g_DelimiterPos for getnextfield 0x004f1d6b; ours was readLineFromFile, which a test note here gave)
// Try wild: do-while with r outside loop scope, initial call seeded


int __cdecl readline(FILE* fileHandle, char* buffer)   // 0x004f1e1b
{
    int charCount = 0;
    g_DelimiterPos = 0;
    int r;
    char c;

    while (1) {
        r = fgetc(fileHandle);  // 0x005c9878
        c = (char)r;
        if (c == -1) { r = -1; break; }
        if (c == 10) { r = 1; break; }
        *(char*)(buffer + charCount) = c;
        ++charCount;
    }
    *(char*)(buffer + charCount) = 0;
    if (r < 0) return -1;
    return charCount;
}
