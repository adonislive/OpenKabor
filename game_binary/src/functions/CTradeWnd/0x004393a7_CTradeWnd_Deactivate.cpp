#include "CInventoryWnd.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CGiveWnd.h"
#include "CTradeWnd.h"
#include "EQPlayer.h"

// 0x004393a7 CTradeWnd_Deactivate
// Mac (__ZN9CTradeWnd10DeactivateEv), PPC (Deactivate__9CTradeWndFv) and MMOBUGS's list (EQClasses.h:4636)
// name it as our code does; the label was ours, Deactivate_or_WndNotification (WndNotification is 0x004395a5).
// thiscall (ECX=this), 0 stack args, RET 0 (LEAVE+RET).
// EBP frame. Saves EBX, ESI, EDI. this=EDI. Zero cache in EBX.

#include "CXWnd.h"


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // g_WaitingForNPC
#include "Packets.h"   // CancelTrade_Struct, message 0x40DB out


extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" int g_0x007d0258;

extern "C" {
    void send_message(int, int, int, int, int);  // 0x0054e51a; send_message (cdecl, 5 args)
}


void CTradeWnd::Deactivate()   // 0x004393a7
{
    Activated = 0;

    if (g_pGiveWnd->Activated != 0) {
        g_pGiveWnd->Deactivate();
    } else {
        Show(0, 1); // 0x00572310
    }

    if (g_pTradeTarget != 0) {
        CancelTrade_Struct pkt;   // message 0x40DB: the trade with this player is cancelled
        pkt.fromid = (short)g_pTradeTarget->SpawnId;
        pkt.action = (short)g_pSelf->SpawnId;
        send_message((int)&g_world, OP_CancelTrade, (int)&pkt, sizeof(pkt), 1);   // 0x0054e51a

        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_HAVE_CANCELLED_THE_TRADE, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
    }

    int walkIdx = 0;
    int counter = 0x10;
    do {
        if (TradeArray[walkIdx]) ::operator delete(TradeArray[walkIdx]);  // 0x005c63b3
        TradeArray[walkIdx] = 0;
        ++walkIdx;
        --counter;
    } while (counter);

    Init(); // 0x00439293
    g_WaitingForNPC = 0;
    g_pTradeTarget = 0;

    if (InventoryWasOpen == 0) {
        g_pInventoryWnd->Deactivate();
    }
}
