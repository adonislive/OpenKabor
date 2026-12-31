// 0x004ef33d token_string_to_client_PARAM [test112]
#pragma optimize("y", off)

#include "StringTable.h"

extern "C" void __cdecl orderedStringExpansion(char* outputBuffer, const char* formatString, char** tokenArray, int maxLength, int expansionFlag);   // 0x004f7ea2

#include "CEverQuest.h"

extern "C" void __cdecl token_string_to_client_PARAM(int clientId, unsigned int stringId, int chatChannel,   // 0x004ef33d
    int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9)
{
    char buffer[1024];
    char* args[9];
    args[0] = (char*)arg1;
    args[1] = (char*)arg2;
    args[2] = (char*)arg3;
    args[3] = (char*)arg4;
    args[4] = (char*)arg5;
    args[5] = (char*)arg6;
    args[6] = (char*)arg7;
    args[7] = (char*)arg8;
    args[8] = (char*)arg9;
    orderedStringExpansion(buffer, g_pStringTable->getString(stringId, 0), args, -1, 0); // 0x004f7ea2; 0x007f9490; 0x00550efe
    g_pEverQuest->dsp_chat(buffer, chatChannel, 1); // 0x00537f99
}
#pragma optimize("", on)
