#include "EqSoundManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "CInventoryWnd.h"
#include "CLootWnd.h"
// 0x00426308 CLootWnd_Activate
// Mac (__ZN8CLootWnd8ActivateEhllll), PPC (Activate__8CLootWndFUcllll) and MMOBUGS's list (EQClasses.h:2785,
// (unsigned char, long x4)); ours: DoLoot_handleLootCorpse (its label said EQ_Main). It opens the loot window for a corpse:
// the refusals (status 0, 2), the coins and their message, the corpse's name, Init 0x004262f9, Show 0x00572310, and
// the inventory window opened (CInventoryWnd::Activate 0x004214aa) if it was closed. Caller: HandleWorldMessage 0x004e829f.
// __thiscall, this=EBX, RET 0x14 (5 stack args)
// Derived fresh from assembly. CXStr-by-value-to-vtable idiom from
// CRaidWnd_ClearPlayerList (0x004307eb) matched twin.

extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

extern "C" int g_0x007d0258;  // (cleared global)

void __cdecl BuildMoneyText(long plat, long gold, long silver, long copper, char* out);   // definer's C++ declaration; 0x004f8ee3


#include "StringTable.h"
#include "CXWnd.h"


#include "CEverQuest.h"




#include "CXStr.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

#define VF virtual void
#undef VF


void CLootWnd::Activate(char lootStatus, unsigned int platinumCoins, unsigned int goldCoins, unsigned int silverCoins, unsigned int copperCoins)   // 0x00426308
{
    char messageBuffer[256];
    char moneyText[256];

    for (int i = 0; i < 30; i++)
        ItemSlotIndex[i] = -1;
    int zero = 0;

    if (lootStatus == 2) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOU_MAY_NOT_LOOT_THIS_CORPSE, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        g_pCorpse = (EQPlayer*)zero;
        g_WaitingForNPC = zero;
        return;
    }

    if (lootStatus == 1 || lootStatus == 3) {
        g_pEqSoundManager->SetMusicSelection(5, 1); // 0x004d54c1
        g_pCharInfo->Platinum += platinumCoins;
        g_pCharInfo->Gold += goldCoins;
        g_pCharInfo->Silver += silverCoins;
        g_pCharInfo->Copper += copperCoins;
        if ((int)(platinumCoins + goldCoins + silverCoins + copperCoins) > 0) {
            g_pEqSoundManager->WavePlay(0x8a, 0); // 0x004d518b
            moneyText[0] = 0;
            BuildMoneyText(platinumCoins, goldCoins, silverCoins, copperCoins, moneyText);   // 0x004f8ee3
            if (g_pCharInfo->IsAutoSplitEnabled != zero)
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_AS_SPLIT), (char*)(moneyText), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            else
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_FROM_THE_CORPSE), (char*)(moneyText), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            g_pEverQuest->dsp_chat(messageBuffer, 0x11d, 1); // 0x00537f99
        }
        int s = 0;
        int n = 0x1e;
        do {
            if ((int)Item[s] != zero) {
                ::operator delete(Item[s]);  // 0x005c63b3
                Item[s] = (EQ_Item*)zero;
            }
            ItemSlotIndex[s] = -1;
            s++;
            n--;
        } while (n != 0);
        g_pSelf->ChangeStance(0x69); // 0x0050be3c
    }
    else if (lootStatus == 0) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_SOMEONE_IS_ALREADY_LOOTING_THAT_CORPSE, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        g_pCorpse = (EQPlayer*)zero;
        g_WaitingForNPC = zero;
        return;
    }

    {
        if ((int)CorpseName != zero) {
            char* name = g_pEverQuest->trimName(g_pCorpse->Name); // 0x00537d39
            ((CXWnd*)(int)CorpseName)->SetWindowTextA(name);
        }
        Init(); // 0x004262f9
        int w230 = (int)LootInvWnd;
        if (w230 != zero) {
            ((CXWnd*)w230)->SetVScrollPos(zero);
        }
        Show(1, 1); // 0x00572310
        Activated = 1;
        char v = g_pInventoryWnd->Activated;
        InventoryWasOpen = v;
        if (v == 0) {
            g_pInventoryWnd->Activate(); // 0x004214aa
        }
    }
}
