
// 0x0040c3f0 CCharacterCreation_GetRaceButtonIndex
// MMOBUGS's list's name only (EQClasses.h:1061, int GetRaceButtonIndex(int)); ours: GetRaceIndexByID. The index of
// a race id among the 14 race buttons (RaceIds), 0 if none. Caller: UpdateScreenZeroButtons 0x0040c21a.

#include "CCharacterCreation.h"
int CCharacterCreation::GetRaceButtonIndex(int raceID)   // 0x0040c3f0
{
    for (int i = 0; i < 14; i++) {
        if (RaceIds[i] == raceID)
            return i;
    }
    return 0;
}
