#include <string.h>  // strlen (the real C runtime header)
#include "EQMisc.h"   // g_tpDelimiter

// 0x004f1d6b getnextfield (PPC's getnextfield(char*, char*): it copies the next field of the line, up to g_tpDelimiter, a newline or the end, and moves g_DelimiterPos past it; ours was copyStringUntilDelimiter)

int __cdecl getnextfield(char* sourceString, char* destBuffer)   // 0x004f1d6b
{
    int terminationFlag = 0;
    char* destPtr = destBuffer;
    do {
        char currentChar = sourceString[g_DelimiterPos];
        *destPtr = currentChar;
        if (currentChar == '\0' || currentChar == '\n' || (int)currentChar == g_tpDelimiter) {
            *destPtr = '\0';
            terminationFlag = 1;
        }
        destPtr++;
        g_DelimiterPos++;
        if (g_DelimiterPos >= strlen(sourceString)) {  // 0x005c69d0
            *destPtr = '\0';
            terminationFlag = 2;
        }
    } while (terminationFlag == 0);
    return strlen(destBuffer);  // 0x005c69d0
}
