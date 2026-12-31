#include <string.h>  // strlen (the real C runtime header)
extern char g_BadNameFilter; // 0x0078bd20; bad-word table base
extern int g_0x0078c0a4; // bad-word count
#include "EQMisc.h"   // g_NameGen
extern int g_0x00799768; // flag
// 0x00505aa6 NameFailsOnBasicChecks
// __cdecl, returns char. EDI=name, param slot reused as short index.

extern "C" char isVowel(char c);              // 0x00505a6c
extern "C" char NameContains(char*, char*, unsigned char);  // 0x00505bda; NameContains

#pragma optimize("y", off)
char NameFailsOnBasicChecks(char *nameString)   // 0x00505aa6
{
    char *name = nameString;
    if (nameString == 0)
        return 1;
    short nameLength = (short)strlen(nameString);  // 0x005c69d0
    nameString = 0;
    if (nameLength > 0) {
        do {
            int currentIndex = (short)(int)nameString;
            if (currentIndex + 2 < (int)nameLength &&
                name[currentIndex] == name[currentIndex + 1] &&
                name[currentIndex] == name[currentIndex + 2])
                return 1;
            if (currentIndex + 3 < (int)nameLength && g_NameGen != 0) {   // 0x00799768
                char *p = name + currentIndex;
                if (isVowel(p[0]) == 0 &&   // 0x00505a6c
                    isVowel(p[1]) == 0 &&   // 0x00505a6c
                    isVowel(p[2]) == 0 &&   // 0x00505a6c
                    isVowel(p[3]) == 0)   // 0x00505a6c
                    return 1;
            }
            nameString = nameString + 1;
        } while ((short)(int)nameString < nameLength);
    }
    short j;
    for (j = 0; (int)j < g_0x0078c0a4; j++) {
        if (NameContains(name, &g_BadNameFilter + (int)j * 0x20, 1))   // 0x0078bd20; 0x00505bda
            return 1;
    }
    return 0;
}
#pragma optimize("y", on)
