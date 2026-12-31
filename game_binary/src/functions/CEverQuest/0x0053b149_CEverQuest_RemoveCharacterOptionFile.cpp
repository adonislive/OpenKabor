
// 0x0053b149 CEverQuest_RemoveCharacterOptionFile
#include <string.h>  // _strnicmp, strcpy, strncpy, strcat, strcspn (the real C runtime header)
#include <stdio.h>  // _unlink (the real C runtime header)

#pragma optimize("y", off)
#include "CEverQuest.h"
extern char g_0x008079ac;   // 0x008079ac
extern "C" char g_0x008079a4[];   // 0x008079a4
void CEverQuest::RemoveCharacterOptionFile(char* charName)   // 0x0053b149
{
    union { char path[1024]; struct { char _pad[512]; char ext[512]; }; };
    strcpy(path, charName);  // 0x005c63c0
    strcat(path, "_");  // 0x005c63d0; 0x00600208
    if (!_strnicmp(g_0x008079a4, "eqworld", 7)) {  // 0x005d6660; 0x008079a4; 0x005fbb6c
        strncpy(ext, &g_0x008079ac, 3);  // 0x005c6f90; 0x008079ac
        ext[3] = 0;
        if (ext[2] == '.') ext[2] = 0;
    } else {
        int dot = strcspn(g_0x008079a4, ".");  // 0x005c70c0; 0x008079a4; 0x005fbb68
        strncpy(ext, g_0x008079a4, dot);  // 0x005c6f90; 0x008079a4
        ext[dot] = 0;
    }
    strcat(path, ext);  // 0x005c63d0
    strcat(path, ".opt");  // 0x005c63d0; 0x00612970
    _unlink(path);  // 0x005ca2a7
}
#pragma optimize("y", on)
