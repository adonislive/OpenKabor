#include "CCharacterSelect.h"
// 0x0040fc71 CCharacterSelect_CreateExplorationModePlayers

class CEverQuest;

#include "EQPlayer.h"

#include "CEverQuest.h"


void CCharacterSelect::CreateExplorationModePlayers()   // 0x0040fc71
{
    int roomIndex = 0;
    for (int i = 0; i < 8; i++) {
        if (i != SelectIndex) {
            if (!IsEmptyCharacterSlot(i)) {   // 0x0040f4c6
                EQPlayer* p = new EQPlayer( // 0x00506802
                    0,
                    g_pEverQuest->CharGenders[i],
                    g_pEverQuest->CharRaces[i],
                    g_pEverQuest->CharClasses[i],
                    g_pEverQuest->CharNames[i]);
                p->Level = g_pEverQuest->CharLevels[i];
                p->ZoneId = g_pEverQuest->CharZoneIds[i];
                g_pEverQuest->SetPlayerAppearanceFromPInfo(p, i, 1); // 0x0053b7dc
                SetRoomLocationByIndex(roomIndex, p); // 0x0040fdcb
                roomIndex++;
            }
        }
    }
}
