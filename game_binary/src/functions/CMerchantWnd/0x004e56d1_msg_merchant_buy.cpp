#include "EQ_HSlider2.h"
#include "Packets.h"   // sell_msg
#include "EQ_HSlider.h"
#include "EqSoundManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <time.h>  // time (the real C runtime header)
extern int g_0x00798730; // g_currentZoneTime
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
#include "CMerchantWnd.h"
// 0x004e56d1 msg_merchant_buy
// __cdecl void(sell_msg* msg), zero-cache EBX, float math

extern "C" unsigned char g_0x008092d8;   // is_new_ui
#include "EQ_Main.h"
extern "C" int  g_0x00798708[]; // g_timerArray
extern "C" int  g_0x007986e0[]; // g_timeArray

extern "C" int  __cdecl HandleMoney(EQ_PC*, long);    // 0x004f2e27; HandleMoney

#include "EQ_Item.h"
#include "CEverQuest.h"

#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


void __cdecl msg_merchant_buy(sell_msg* msg)   // 0x004e56d1
{
    int zero = 0;
    char chatMessage[512];

    if (g_bNewUI != 0) {
        g_pMerchantWnd->FinishBuyingItem(msg);   // 0x0063d664; 0x00427ad6
        return;
    }
    if (g_pEQMain == (EQ_Main*)zero)
        return;

    {
        EQ_HSlider2* hs2 = g_pHSlider2;
        if (hs2 != (EQ_HSlider2*)zero && hs2->Active != zero)
            hs2->Deactivate();
    }
    {
        EQ_HSlider* hs = g_pHSlider;
        if (hs != (EQ_HSlider*)zero && hs->Active != zero) {
            hs->Cancelled = 1;
            g_pHSlider->Deactivate();
        }
    }

    if (g_WaitingForServerAck > zero)
        g_WaitingForServerAck = g_WaitingForServerAck - 1;
    else
        g_WaitingForServerAck = zero;

    g_0x00798730 = g_0x00798730 + 1;
    if (g_0x00798730 > 9)
        g_0x00798730 = zero;

    g_0x00798708[g_0x00798730] = 0xd;
    g_0x007986e0[g_0x00798730] = ((int)time((long*)(zero)));  // 0x005c664d
    g_pEQMain->NeedsRedraw = 1;

    if (msg != (sell_msg*)zero
        && msg->slot >= 0
        && g_pEQMain->ItemList[msg->slot] != (EQ_Item*)zero) {
        if (HandleMoney(g_pCharInfo, msg->value) == zero) {   // 0x004f2e27
            g_pCharInfo->Copper = zero;
            g_pCharInfo->Silver = zero;
            g_pCharInfo->Gold = zero;
            g_pCharInfo->Platinum = zero;
        } else {
            g_pEqSoundManager->WavePlay(0x8a, (void*)(zero)); // 0x004d518b
        }

        if (g_pMerchant == (EQPlayer*)zero)
            build_token_string_PARAM((char*)(chatMessage), (int)(STR_YOU_GIVE_TO), (char*)((g_pEQMain->ItemList[msg->slot])
                        ->ValueSBuy(g_pEQMain->PriceRate, msg->quantity)), "the merchant", (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* ValueSBuy 0x004cdcaa */;   // 0x005fd570
        else
            build_token_string_PARAM((char*)(chatMessage), (int)(STR_YOU_GIVE_TO), (char*)((g_pEQMain->ItemList[msg->slot])
                        ->ValueSBuy(g_pEQMain->PriceRate, msg->quantity)), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* ValueSBuy 0x004cdcaa */ /* 0x00537d39 */;
        g_pEverQuest->dsp_chat((char*)((int)chatMessage)); // 0x005380fd
    } else {
        if (msg->slot >= 0) {
            if (g_pEQMain->ItemList[msg->slot] != (EQ_Item*)zero) {
                ::operator delete(g_pEQMain->ItemList[msg->slot]);  // 0x005c63b3
                g_pEQMain->ItemList[msg->slot] = (EQ_Item*)zero;
            }
            g_pEverQuest->dsp_chat( (char*)(// 0x005380fd
                (int)g_pStringTable->getString(STR_ALREADY_SOLD, (bool*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)(zero)))))))))))))))); // 0x007f9490; 0x00550efe
        } else {
            g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
                (int)g_pStringTable->getString(STR_COULD_NOT_PURCHASE_YOU_MAY_ONLY, (bool*)(zero))), 0xd, 1); // 0x007f9490; 0x00550efe
            goto endlab;
        }
    }

endlab:
    g_pEQMain->MerchantReady = 1;
    g_pEQMain->NeedsRedraw = 1;
}
