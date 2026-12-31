#include "EQ_Bag.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
extern int g_0x0063beb0; // oldScreenMode
// 0x00470ee3 EQ_Main_cancelTrade
// __thiscall, this=ESI, zero=EBX, frame 0x60
// Backbone copied from solved twin 0x004710bb EQ_Main_doTrade.

extern "C" void send_message(void*, int, void*, int, int);  // 0x0054e51a

#include "CXWnd.h"

#include "EQ_Main.h"

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" int g_0x007d0258;     // characterStatusEffect

#include "CDisplay.h"
#include "EQMisc.h"   // g_ScreenMode
#include "Packets.h"   // CancelTrade_Struct 0x40DB, eq_exception 0x4148 (out)
void EQ_Main::cancelTrade()   // 0x00470ee3
{
    int zero = 0;
    unsigned int messageData;   // message 0x40DB below, then the loop counter
    eq_exception buf;   // message 0x4148, sent with oldNum -4 and the g_WaitingForNPC count

    if (g_pTradeTarget != 0) {
        CancelTrade_Struct& cancel = *(CancelTrade_Struct*)&messageData;   // message 0x40DB: cancel the trade (the partner's id in fromid, ours in action)
        cancel.fromid = g_pTradeTarget->SpawnId;
        cancel.action = g_pSelf->SpawnId;
        send_message(&g_world, OP_CancelTrade, &cancel, sizeof(cancel), 1);   // 0x0054e51a
    }

    if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
        g_pHSlider2->Deactivate();   // CXWnd slot 2

    if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
        g_pHSlider->Cancelled = 1;
        g_pHSlider->Deactivate();   // CXWnd slot 2
    }

    if (g_pBag2->Active != 0) {
        (g_pBag2->Container)->isOpen = (char)zero;
        g_pBag2->Deactivate();   // CXWnd slot 2
        g_pBag2->Container = (EQ_Container*)zero;
    }

    if (g_pBag1->Active != 0) {
        (g_pBag1->Container)->isOpen = (char)zero;
        g_pBag1->Deactivate();   // CXWnd slot 2
        g_pBag1->Container = (EQ_Container*)zero;
    }

    EQ_Item** p = TradeTargetItems;
    messageData = 8;
    do {
        EQ_Item* a = p[TradeMyItems - TradeTargetItems];   // TradeMyItems[i]: one walker over both arrays
        if (a != 0) {
            ::operator delete(a);  // 0x005c63b3
            p[TradeMyItems - TradeTargetItems] = (EQ_Item*)zero;
        }
        EQ_Item* b = *p;
        if (b != 0) {
            ::operator delete(b);  // 0x005c63b3
            *p = (EQ_Item*)zero;
        }
        p++;
        messageData--;
    } while (messageData != 0);

    int* t = TradeTargetMoney;
    int j = 4;
    do {
        t[TradeMyMoney - TradeTargetMoney] = zero;   // TradeMyMoney[i]: one walker over both arrays
        t[0] = zero;
        t++;
        j--;
    } while (j != 0);

    g_pTradeTarget = (EQPlayer*)zero;
    TradeOpen = zero;
    Unknown63218 = zero;
    TradeAcceptedSelf = zero;
    TradeAcceptedOther = zero;
    Deactivate();
    CurrentScreen = PreviousScreen;
    Activate();

    if (--g_WaitingForNPC != 0) {
        buf.oldNum = 0xfffffffc;
        buf.newNum = g_WaitingForNPC;
        buf.msg = 3;
        send_message(&g_world, OP_ClientError, &buf, sizeof(buf), 1);   // 0x0054e51a
    }

    g_WaitingForNPC = zero;
    g_pEQMain->TradeInputEnabled = zero;
    if (g_0x0063beb0 == 2) {
        g_ScreenMode = 2;
        EQ_Main* cui = g_pEQMain;
        if (cui != 0)
            cui->NeedsRedraw = 1;
        g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
    }
}
