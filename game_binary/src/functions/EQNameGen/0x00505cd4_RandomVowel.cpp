
// 0x00505cd4 RandomVowel
// No source names it; the old label and file name were CreateName3.
// Returns a random vowel from "aeiouy"

#include "EQMisc.h"

extern "C" void* memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

#pragma optimize("y", off)
char RandomVowel()   // 0x00505cd4
{
    char buf[8];
    int r = RandNbr();
    memcpy(buf, "aeiouy", 7);   // 0x0060fc58
    char idx = (char)(r % 6);
    return buf[idx];
}
#pragma optimize("", on)
