#include "EQPlayer.h"
// 0x0050820e GetPlayerFromPartialName (MMOBUGS EQClasses.h:5643, static EQPlayer* __cdecl GetPlayerFromPartialName(char*), with no address there: taken by its name and arguments; Mac and PPC EQPlayer::get_player_partial_name(char*), in this slot; our earlier name get_player_partial_name, a C function)
// A C function with MMOBUGS's types: as MMOBUGS's static member, MainThread 0x005589d1's pinned scope table $T5879 becomes
// $T5881, the change that read 0 of 4 for GetPlayerFromName 0x005081db (try P1).
#include <string.h>  // _strnicmp, strlen (the real C runtime header)

#include "CEverQuest.h"

#pragma optimize("y", off)
extern "C" EQPlayer* __cdecl GetPlayerFromPartialName(char *partialName)   // 0x0050820e
{
    char *trimmed = g_pEverQuest->trimName(partialName); // 0x00537d39
    short nameLength = (short)strlen(trimmed);  // 0x005c69d0
    EQPlayer* bestMatch = 0;
    if (nameLength > (short)bestMatch) {
        EQPlayer* currentEntity = g_pEntityList;
        int bestMatchLen = (int)bestMatch;
        if ((int)currentEntity != (int)bestMatch) {
            volatile int searchLen = (int)nameLength;
            do {
                if (_strnicmp(  // 0x005d6660
                        g_pEverQuest->trimName(currentEntity->Name), // 0x00537d39
                        g_pEverQuest->trimName(partialName), // 0x00537d39
                        *(int *)&searchLen) == 0) {
                    char *entityName = currentEntity->Name;
                    if (bestMatch != 0) {
                        unsigned int entLen = strlen(entityName);  // 0x005c69d0
                        if (entLen >= (unsigned)bestMatchLen) {
                            goto skip;
                        }
                    }
                    bestMatch = currentEntity;
                    bestMatchLen = strlen(currentEntity->Name);  // 0x005c69d0
skip: ;
                }
                currentEntity = currentEntity->Next;
            } while (currentEntity != 0);
        }
        return bestMatch;
    } else {
        bestMatch = 0;
        return bestMatch;
    }
}
#pragma optimize("", on)
