extern "C" char* __cdecl strcpy(char*, const char*);

#include "CXStr.h"

// 0x0043665b copyStringAndInitCXStr
// A free function, not a CXStr member (the label had CXStr_ in front); our code's name, as no source names this address.
// One of the Suite_EQ module's free functions.
extern "C" unsigned char __cdecl copyStringAndInitCXStr(char* destBuffer, const char* sourceString, CXStr* targetCXStr, char* needsFormatting)   // 0x0043665b
{
    strcpy(destBuffer, sourceString);
    *targetCXStr = destBuffer;
    *needsFormatting = 0;
    return 1;
}
