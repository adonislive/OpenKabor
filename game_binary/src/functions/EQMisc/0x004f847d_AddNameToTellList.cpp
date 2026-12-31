#include <string.h>  // strcpy, _stricmp (the real C runtime header)
#include "EQMisc.h"   // g_LastTell

extern "C" char g_0x007ce45c[50][64];   // g_LastTell


void __cdecl AddNameToTellList(char* playerName)   // 0x004f847d
{
    char savedTopEntry[64];

    if (g_LastTell[49][0] != 0) {
        strcpy(savedTopEntry, g_LastTell[49]);  // 0x005c63c0
    } else {
        savedTopEntry[0] = 0;
    }

    char* sourcePtr = g_LastTell[49];
    do {
        strcpy(sourcePtr, sourcePtr - 0x40);  // 0x005c63c0
        sourcePtr -= 0x40;
    } while ((int)sourcePtr >= (int)g_LastTell[1]);

    strcpy(g_LastTell[0], playerName);  // 0x005c63c0
    last_tell_index = 0;

    int entryIndex = 1;
    char* currentEntryPtr = g_LastTell[1];
    while ((int)currentEntryPtr < (int)g_LastTell[50]) {
        if (_stricmp(g_LastTell[0], currentEntryPtr) == 0) {  // 0x005ca3d0
            if (entryIndex < 0x31) {
                int j = entryIndex;
                do {
                    strcpy(g_LastTell[j], g_LastTell[j + 1]);  // 0x005c63c0
                    j++;
                } while (j < 0x31);
            }
            if (savedTopEntry[0] != 0) {
                strcpy(g_LastTell[49], savedTopEntry);  // 0x005c63c0
            }
            return;
        }
        currentEntryPtr += 0x40;
        entryIndex++;
    }
}
