#include "EQ_Bag.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
extern int g_0x0063beb0; // oldScreenMode
extern int g_0x00799784; // campExitCode
// 0x004710bb EQ_Main_doTrade
// __thiscall, this=ESI, zero=EBX, frame 0x60


#include "EQ_Main.h"




#include "CEverQuest.h"
extern "C" int g_0x007d0258;          // characterStatusEffect
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" void send_message(void*, int, void*, int, int);  // 0x0054e51a; send_message

#include "CDisplay.h"
#include "EQMisc.h"   // g_ScreenMode
#include "Packets.h"   // eq_exception, message 0x4148 out
void EQ_Main::doTrade()   // 0x004710bb
{
    int zero = 0;
    int i;
    eq_exception buf;   // message 0x4148, sent with oldNum -4 and the g_WaitingForNPC count

    g_pBag1->Deactivate();
    g_pBag1->Container = (EQ_Container*)zero;
    g_pBag2->Deactivate();
    g_pBag2->Container = (EQ_Container*)zero;

    EQ_Item** p = TradeTargetItems;
    i = 8;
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
        i--;
    } while (i != 0);

    int* t = TradeTargetMoney;
    int j = 4;
    do {
        t[TradeMyMoney - TradeTargetMoney] = zero;   // TradeMyMoney[i]: one walker over both arrays
        t[0] = zero;
        t++;
        j--;
    } while (j != 0);

    g_0x00799784 = 9;
    g_pEverQuest->SavePC(0, 1, 0x10); // 0x00535eca

    g_pTradeTarget = (EQPlayer*)zero;
    TradeOpen = zero;
    Unknown63218 = zero;
    TradeAcceptedSelf = zero;
    TradeAcceptedOther = zero;

    EQ_Bag* b1 = g_pBag1;
    if (b1 != 0 && b1->Active != 0 && b1->TradeMyBag != 0)
        b1->Deactivate();

    EQ_Bag* b2 = g_pBag2;
    if (b2 != 0 && b2->Active != 0 && b2->TradeMyBag != 0)
        b2->Deactivate();

    Deactivate();
    CurrentScreen = PreviousScreen;
    Activate();

    if (--g_WaitingForNPC != 0) {
        buf.oldNum = 0xfffffffc;
        buf.newNum = g_WaitingForNPC;
        buf.msg = 4;
        send_message(&g_world, OP_ClientError, &buf, sizeof(buf), 1);   // 0x0054e51a
    }
    g_WaitingForNPC = zero;

    if (g_0x0063beb0 == 2) {
        g_ScreenMode = 2;
        EQ_Main* cui = g_pEQMain;
        if (cui != 0)
            cui->NeedsRedraw = 1;
        g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
    }
}
