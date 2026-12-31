#include "EqSoundManager.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "EQ_PC.h"
extern int g_0x0063beb0; // oldScreenMode
// 0x0047f42b EQ_Main_DoLoot
extern "C" void* memset(void* dst, int val, unsigned int len);
#pragma intrinsic(memset)

extern "C" int g_0x007d0258;  // g_characterStatusEffect
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)


#include "StringTable.h"
#include "EQ_Main.h"

#include "CEverQuest.h"

extern "C" void send_message(int world, int op, void* buf, int size, int flag);   // 0x0054e51a
void __cdecl BuildMoneyText(long plat, long gold, long silver, long copper, char* out);   // definer's C++ declaration; 0x004f8ee3

#include "CDisplay.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "Packets.h"   // eq_exception, message 0x4148 out
void EQ_Main::DoLoot(unsigned char lootStatus, int platinum, int gold, int silver, int copper)   // 0x0047f42b (unsigned char: Mac, PPC; was char)
{
    int zero = 0;
    char messageBuffer[256];
    char moneyText[128];
    eq_exception clientError;   // message 0x4148, sent with oldNum -4 and the g_WaitingForNPC count

    memset(LootSlots, -1, 60);

    if (lootStatus == 2) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOU_MAY_NOT_LOOT_THIS_CORPSE, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        g_pCorpse = (EQPlayer*)zero;
        LootReady = zero;
        if ((g_WaitingForNPC += -1) != zero) {
            clientError.oldNum = 0xfffffffc;
            clientError.newNum = g_WaitingForNPC;
            clientError.msg = 7;
            send_message((int)&g_world, OP_ClientError, &clientError, sizeof(clientError), 1);   // 0x0054e51a
        }
        g_WaitingForNPC = zero;
    }
    else if (lootStatus == 1 || lootStatus == 3) {
        LootCloseSent = zero;
        LootReady = 1;
        g_pEqSoundManager->SetMusicSelection(5, 1); // 0x004d54c1
        if (g_ScreenMode == 2 && g_mouse_screen_res_x == 0x280) {
            g_0x0063beb0 = 2;
            g_ScreenMode = 1;
            NeedsRedraw = 1;
            g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
        }
        g_pCharInfo->Platinum += platinum;
        g_pCharInfo->Gold += gold;
        g_pCharInfo->Silver += silver;
        g_pCharInfo->Copper += copper;
        if (platinum + gold + silver + copper > 0) {
            g_pEqSoundManager->WavePlay(0x8a, (void*)(zero)); // 0x004d518b
            moneyText[0] = 0;
            BuildMoneyText(platinum, gold, silver, copper, moneyText);   // 0x004f8ee3
            if (g_pCharInfo->IsAutoSplitEnabled != zero)
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_AS_SPLIT), (char*)(moneyText), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            else
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_FROM_THE_CORPSE), (char*)(moneyText), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            g_pEverQuest->dsp_chat(messageBuffer, 0x11d, 1); // 0x00537f99
        }
        {
            short* lootSlotPtr = LootSlots;
            EQ_Item** lootItemPtr = ItemList;
            int i = 0x1e;
            do {
                if ((int)*lootItemPtr != zero) {
                    ::operator delete((void*)*lootItemPtr);  // 0x005c63b3
                    *lootItemPtr = (EQ_Item*)zero;
                    *lootSlotPtr = -1;
                } else {
                    *lootSlotPtr = -1;
                }
                lootItemPtr++;
                lootSlotPtr++;
                i--;
            } while (i != zero);
        }
        ItemListPage = (char)zero;
        g_pControlledPlayer->ChangeStance(0x69); // 0x0050be3c
        Deactivate();
        char old = CurrentScreen;
        DetailedInventoryOpen = zero;
        CurrentScreen = 4;
        ShowCharacterDoll = 1;
        LootOpen = 1;
        PreviousScreen = old;
        Activate();
    }
    else if (lootStatus == 0) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_SOMEONE_IS_ALREADY_LOOTING_THAT_CORPSE, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        g_WaitingForNPC = g_WaitingForNPC + -1;
        g_pCorpse = (EQPlayer*)zero;
        if (g_WaitingForNPC != zero) {
            clientError.oldNum = 0xfffffffc;
            clientError.newNum = g_WaitingForNPC;
            clientError.msg = 7;
            send_message((int)&g_world, OP_ClientError, &clientError, sizeof(clientError), 1);   // 0x0054e51a
        }
        g_WaitingForNPC = zero;
        LootReady = zero;
    }
}
