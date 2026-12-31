#include "EQPlayer.h"
// 0x005082a1 GetClosestPlayerFromPartialName (MMOBUGS EQClasses.h:5642, static EQPlayer* __cdecl GetClosestPlayerFromPartialName(char*, EQPlayer*), with no address there: taken by its name and arguments; Mac and PPC EQPlayer::get_closestplayer_pm(char*, EQPlayer*), in this slot; our earlier name EQPlayer_findEntityByPartialName, a C function)
// A C function with MMOBUGS's types: as MMOBUGS's static member, MainThread 0x005589d1's pinned scope table $T5879 becomes
// $T5882, the change that read 0 of 4 for GetPlayerFromName 0x005081db (try P1).
#include <string.h>  // _strnicmp, strlen (the real C runtime header)
extern "C" EQPlayer* __cdecl GetPlayerFromName(const char* playerName);   // 0x005081db

#pragma optimize("y", off)
extern "C" EQPlayer* __cdecl GetClosestPlayerFromPartialName(char *partialName, EQPlayer *sourceEntity)   // 0x005082a1
{
    float closestDistance;
    *(int *)&closestDistance = 0x76317e63;
    EQPlayer* result = GetPlayerFromName(partialName);   // 0x005081db
    if (result != 0) {
        return result;
    }
    short nameLength = (short)strlen(partialName);  // 0x005c69d0
    EQPlayer* closestEntity = 0;
    if (nameLength > 0) {
        EQPlayer *current = g_pEntityList;   // the spawn list
        if (current != 0) {
            do {
                if (current->Type <= 1) {
                    int sLen = (int)nameLength;
                    char *name = &current->Name[0];
                    int cmp1 = _strnicmp(name, partialName, sLen);  // 0x005d6660
                    if (cmp1 == 0 || (name[0] == '#' && _strnicmp(&current->Name[1], partialName, sLen) == 0)) {  // 0x005d6660
                        float deltaX = sourceEntity->Y - current->Y;
                        float deltaY = sourceEntity->X - current->X;
                        float deltaZ = sourceEntity->Z - current->Z;
                        float dist = deltaZ * deltaZ + deltaY * deltaY + deltaX * deltaX;
                        if (current == g_pEntityList || dist < closestDistance) {
                            closestDistance = dist;
                            closestEntity = current;
                        }
                    }
                }
                current = current->Next;
            } while (current != 0);
        }
    }
    return closestEntity;
}
#pragma optimize("y", on)
