#include "EqSoundManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "CInventoryWnd.h"
#include "CBankWnd.h"

// 0x00404758 CBankWnd::Activate — pure C++
// Twin: CTextEntryWnd::Activate (CXStr_te with copy ctor + empty dtor)

#include "CXStr.h"

#include "CXWnd.h"
#include "EQ_Character.h"

#include "CEverQuest.h"


#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8; _EverQuestinfo, g_EverQuestinfo


#define VF virtual void
#undef VF




#pragma optimize("y", off)
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
void CBankWnd::Activate(EQPlayer* bankerEntity)   // 0x00404758
{
    Init(); // 0x00404749
    g_pBanker = bankerEntity;
    g_pCharInfo->MakeMeVisible(0); // 0x004c0a0f

    char buf[512];
    build_token_string_PARAM((char*)(buf), (int)(STR_TELLS_YOU_WELCOME_TO_MY_BANK), (char*)((int)(g_pEverQuest->trimName(g_pBanker->Name))), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
    g_pEverQuest->dsp_chat((char*)((int)buf)); // 0x005380fd

    if (g_EverQuestinfo.AutoAttack) {   // 0x007f6ffe
        g_EverQuestinfo.SetAutoAttack(0);
        g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
            (int)g_pStringTable->getString(STR_AUTO_ATTACK_OFF, 0)), 0xd, 1);   // 0x007f9490; 0x00550efe
    }

    g_pEqSoundManager->SetMusicSelection(3, 1); // 0x004d54c1

    if ((CXWnd*)BankerName) {
        ((CXWnd*)BankerName)->SetWindowTextA(
            CXStr((const char*)(g_pEverQuest->trimName(g_pBanker->Name)))); // 0x00537d39
    }

    UpdateMoneyDisplay(); // 0x00404c58
    Show(1, 1); // 0x00572310
    Activated = 1;

    char invState = g_pInventoryWnd->Activated;
    SavedInvState = invState;
    if (!invState) {
        g_pInventoryWnd->Activate(); // 0x004214aa
    }
}
#pragma optimize("y", on)
