#include "EqSoundManager.h"
#include "StringTable.h"   // the constants this file now names
#include "EQPlayer.h"
extern int g_0x0063beb0; // oldScreenMode
// 0x0047ef9f EQ_Main_DoMerchant - thiscall, this=ESI, RET 4, 284B
// if(isActivating): reset merchant slots, swap UI, music. else: trim name, chat msg.



#include "EQ_Main.h"
#include "CEverQuest.h"

#include "CDisplay.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void EQ_Main::DoMerchant(unsigned char isActivating)   // 0x0047ef9f (unsigned char: Mac, PPC; was char)
{
    if (isActivating == 1) {
        if (g_ScreenMode == 2 && g_mouse_screen_res_x == 0x280) {
            g_0x0063beb0 = 2;
            g_ScreenMode = 1;
            g_pEQMain->NeedsRedraw = 1;
            g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
        }
        EQ_Item** p = ItemList;
        int i = 0x1e;
        do {
            if (*p) {
                ::operator delete(*p);  // 0x005c63b3
                *p = 0;
            }
            p++;
            i--;
        } while (i != 0);
        MerchantCloseSent = 0;
        MerchantReady = 1;
        Deactivate();
        ItemListPage = 0;
        PreviousScreen = CurrentScreen;
        ShowCharacterDoll = 1;
        CurrentScreen = 4;
        MerchantOpen = 1;
        Activate();
        g_pEqSoundManager->SetMusicSelection(6, 1); // 0x004d54c1
    } else {
        char chatMessage[128];
        build_token_string_PARAM((char*)(chatMessage), (int)(STR_MERCHANT_BUSY_TELL), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        g_pMerchant = 0;
        g_pEverQuest->dsp_chat(chatMessage, 0x111, 1); // 0x00537f99
    }
}
