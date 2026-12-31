
// 0x004ef2d8 build_token_string_PARAM
#pragma optimize("y", off)

#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM: its extern "C" declaration gives this definition C linkage

extern "C" void __cdecl orderedStringExpansion(char* outputBuffer, const char* formatString, char** tokenArray, int maxLength, int expansionFlag);   // 0x004f7ea2

// 0x004ef2d8
char* build_token_string_PARAM(char* outputBuffer, int stringId, char* tokenParam1, char* tokenParam2, char* tokenParam3, char* tokenParam4, char* tokenParam5, char* tokenParam6, char* tokenParam7, char* tokenParam8, char* tokenParam9)   // 0x004ef2d8 (Mac / PPC name and types, C linkage from EQMisc.h -- one-time exception, see there)
{
    char* tokenArray[9];
    tokenArray[0] = tokenParam1;
    tokenArray[1] = tokenParam2;
    tokenArray[2] = tokenParam3;
    tokenArray[3] = tokenParam4;
    tokenArray[4] = tokenParam5;
    tokenArray[5] = tokenParam6;
    tokenArray[6] = tokenParam7;
    tokenArray[7] = tokenParam8;
    tokenArray[8] = tokenParam9;

    orderedStringExpansion(outputBuffer, g_pStringTable->getString(stringId, 0), tokenArray, -1, 0); // 0x004f7ea2; 0x007f9490; 0x00550efe
    return outputBuffer;
}
