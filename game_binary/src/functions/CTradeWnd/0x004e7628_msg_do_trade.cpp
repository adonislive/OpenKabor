#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CTradeWnd.h"
// 0x004e7628 msg_do_trade
extern "C" unsigned char g_0x008092d8;
#include "EQ_Main.h"

#include "EQMisc.h"   // g_bNewUI
struct VWnd_dt { virtual void Destroy(); virtual void func1(); virtual void Activate(); };

extern "C" void __cdecl msg_do_trade()   // 0x004e7628
{
    if (g_bNewUI != 0) {
        if (g_pTradeWnd->Activated != 0) {
            g_pTradeWnd->CompleteTrade(); // 0x00439902
        }
        return;
    }
    EQ_Main* eqMain = g_pEQMain;
    if (eqMain == 0)
        return;
    if (eqMain->TradeOpen == 0)
        return;
    EQ_HSlider2* wnd1 = g_pHSlider2;
    if (wnd1 != 0 && wnd1->Active != 0) {
        ((VWnd_dt*)wnd1)->Activate();
    }
    EQ_HSlider* wnd2 = g_pHSlider;
    if (wnd2 != 0 && wnd2->Active != 0) {
        wnd2->Cancelled = 1;
        g_pHSlider->Deactivate();
    }
    g_pEQMain->doTrade(); // 0x004710bb
}
