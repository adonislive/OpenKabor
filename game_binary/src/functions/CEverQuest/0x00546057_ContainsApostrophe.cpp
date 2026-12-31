
// 0x00546057 ContainsApostrophe
// Ours; PPC's NameHasApostr__FPc, in this function's slot, is a short form (a note). The old label and file name were strlen.
// Validates string for single quotes


#include <string.h>  // strlen (the real C runtime header)
extern "C" int __cdecl ContainsApostrophe(char* str)   // 0x00546057
{
    if (!str) return 1;
    int len = strlen(str);  // 0x005c69d0
    for (int i = 0; i < len; i++) {
        if (str[i] == 0x27) return 1;
    }
    return 0;
}
