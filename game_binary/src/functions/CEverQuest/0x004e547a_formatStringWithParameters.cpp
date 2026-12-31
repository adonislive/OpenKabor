
#include "StringTable.h"


extern "C" void __cdecl orderedStringExpansion(char* output, const char* str, char** args, int count, int flags);   // 0x004f7ea2

// 0x004e547a formatStringWithParameters
#pragma optimize("y", off)
void __cdecl formatStringWithParameters(char* output, int stringId,   // 0x004e547a
    char* param1, char* param2, char* param3, char* param4, char* param5, char* param6, char* param7, char* param8, char* param9)
{
    char* args[9];
    args[0] = param1;
    args[1] = param2;
    args[2] = param3;
    args[3] = param4;
    args[4] = param5;
    args[5] = param6;
    args[6] = param7;
    args[7] = param8;
    args[8] = param9;
    orderedStringExpansion(output, g_pStringTable->getString(stringId, 0), args, -1, 0); // 0x004f7ea2; 0x007f9490; 0x00550efe
}
#pragma optimize("", on)
