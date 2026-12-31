#include "CDisplay.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQ_PC.h"

// 0x0053271e CEverQuest_LeftClickedOnPlayer
#include <string.h>  // _stricmp (the real C runtime header)
extern "C" {
}

#include "CEverQuest.h"
void CEverQuest::LeftClickedOnPlayer(EQPlayer* clickedEntity)   // 0x0053271e
{
    EQPlayer* oldTarget = g_pTarget;
    int charSel = (int)g_pCharacterSelect;
    if (charSel && ((CCharacterSelect*)charSel)->Activated) {
        if (!((CCharacterSelect*)charSel)->Explore) return;
        char* targetName = clickedEntity->Name;
        int i;
        for (i = 0; i < 8; i++) {
            if (!_stricmp(CharNames[i], targetName)) {  // 0x005ca3d0
                g_pCharacterSelect->SelectCharacter(i, 1); // 0x0040f56d
                return;
            }
        }
    } else {
        g_pTarget = clickedEntity;
        if (clickedEntity && clickedEntity->Race < 0x8cd) {
            int eType = clickedEntity->BodyType;
            if (eType == 0xb || eType == 0x41 || eType == 0x43 || eType == 0x3c) {   // a body type without a client text (GetBodyTypeDesc names none): stays a number
                g_pTarget = oldTarget;
            }
        }
        if (g_pCharInfo->Inventory[0] || g_pDisplay->CursorMoneyType) {
            DropItemOrMoneyOnPlayer(clickedEntity);
        }
    }
}
