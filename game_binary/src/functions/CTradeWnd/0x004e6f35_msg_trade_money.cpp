#include "EQPlayer.h"
#include "Packets.h"   // trademoney, message 0x40E4
#include "CTradeWnd.h"

// 0x004e6f35 msg_trade_money
// PPC names it, msg_trade_money(trademoney*), the same record; ours was CTradeWnd_SetHisMoney. Mac's
// CTradeWnd::SetHisMoney(int, long) is another function, the member 0x00439f43 it calls. Message 0x40E4 (TradeCoins).

extern "C" unsigned char g_0x008092d8;     // is_new_ui
#include "EQ_Main.h"
#include "EQMisc.h"   // g_bNewUI

extern "C" void msg_trade_money(trademoney* msg)   // 0x004e6f35; message 0x40E4
{
    if (msg == 0) return;
    if (g_bNewUI != 0) {
        if (g_pTradeTarget == 0) return;
        int idx = 3 - msg->type;
        int amount = g_pTradeWnd->HisMoneyAmount[idx] + msg->amt;
        g_pTradeWnd->SetHisMoney(idx, amount); // 0x00439f43
        return;
    }
    if (g_pEQMain == 0) return;
    if (g_pEQMain->TradeOpen == 0) return;
    if (g_pTradeTarget == 0) return;
    int idx = msg->type;
    int* p = &g_pEQMain->TradeTargetMoney[3 - idx];   // on purpose through a pointer: as TradeTargetMoney[3 - idx] += .. the code changes (0 of 4, measured)
    *p += msg->amt;
    g_pEQMain->TradeAcceptedOther = 0;
    g_pEQMain->TradeAcceptedSelf = 0;
    g_pEQMain->NeedsRedraw = 1;
}
