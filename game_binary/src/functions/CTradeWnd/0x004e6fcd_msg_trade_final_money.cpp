#include "EQ_HSlider2.h"
#include "Packets.h"   // trademoney
#include "EQ_HSlider.h"
#include "EQ_PC.h"

// 0x004e6fcd msg_trade_final_money
// PPC names it, msg_trade_final_money(trademoney*), the same record; ours was msg_trade_money_update (file
// UpdateMoneyDisplay). Message 0x413D (TradeMoneyUpdate), next to msg_trade_final_ieq 0x004e6624's 0x413E, as PPC pairs them.

extern "C" unsigned char g_0x008092d8;  // is_new_ui (byte)
#include "EQ_Main.h"
#include "EQMisc.h"   // g_bNewUI


void __cdecl msg_trade_final_money(trademoney* msg)   // 0x004e6fcd
{
    if (msg == 0) return;
    EQ_PC* charInfo = g_pCharInfo;
    if (charInfo != 0) {
        unsigned char coinType = msg->type;
        switch (coinType) {
        case 0: charInfo->Copper += msg->amt; break;
        case 1: charInfo->Silver += msg->amt; break;
        case 2: charInfo->Gold += msg->amt; break;
        case 3: charInfo->Platinum += msg->amt; break;
        }
    }
    if (g_bNewUI != 0) return;
    if (g_pEQMain == 0) return;
    if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0) {
        g_pHSlider2->Deactivate();
    }
    if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
        g_pHSlider->Cancelled = 1;
        g_pHSlider->Deactivate();
    }
    g_pEQMain->NeedsRedraw = 1;
}
