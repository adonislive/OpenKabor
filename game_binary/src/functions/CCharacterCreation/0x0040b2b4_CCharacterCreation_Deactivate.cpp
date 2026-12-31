#include "CCharacterSelect.h"
#include "CCharacterCreation.h"

// 0x0040b2b4 CCharacterCreation_Deactivate

#include "CXWnd.h"

#include "CEverQuest.h"


void CCharacterCreation::Deactivate()   // 0x0040b2b4
{
    CCharacterSelect* info = g_pCharacterSelect;
    if (info->LocationByClass) {
        g_pEverQuest->FreeSwitches(); // 0x00547286
    }
    IsInitialized = 0;
    Show(0, 1); // 0x00572310
}
