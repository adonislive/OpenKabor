#include "EqSoundManager.h"
#include "EQPlayer.h"
#include "CInventoryWnd.h"
#include "CMerchantWnd.h"
#include "CButtonWnd.h"
#include "CLabel.h"
// 0x00426f18 CMerchantWnd::Activate

#include "CXStr.h"

#include "CXWnd.h"
#define VF virtual void
#undef VF

#include "CEverQuest.h"


#pragma optimize("y", off)
void CMerchantWnd::Activate(EQPlayer* entity, float greed)   // 0x00426f18
{
    Init(); // 0x00426ee0
    g_pMerchant = entity;
    MerchantGreed = greed;
    g_pEqSoundManager->SetMusicSelection(6, 1); // 0x004d54c1
    if (MerchantName) {
        char* trimmed = g_pEverQuest->trimName(g_pMerchant->Name); // 0x00537d39
        MerchantName->SetWindowTextA(trimmed);
    }
    Show(1, 1); // 0x00572310
    Activated = 1;
    char invFlag = g_pInventoryWnd->Activated;
    InventoryWasOpen = invFlag;
    if (!invFlag)
        g_pInventoryWnd->Activate(); // 0x004214aa
}
#pragma optimize("", on)
