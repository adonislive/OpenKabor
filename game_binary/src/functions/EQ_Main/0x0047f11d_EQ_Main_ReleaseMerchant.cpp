#include "EQ_Bag.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EqSoundManager.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
extern int g_0x0063beb0; // oldScreenMode
extern int g_0x00799784; // campExitCode
// 0x0047f11d EQ_Main_ReleaseMerchant
// thiscall, this=ESI. Twin: CEverQuest_LeaveBankMode 0x00528c88

extern "C" {
void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a; send_message/OpCode
    // each "extern" line below is defined in the named data file
    extern int g_0x007d0258;      // g_characterStatusEffect (CEverQuest_data.cpp)
}

#include "EQ_Overlay.h"
#include "EQ_Main.h"
#include "CEverQuest.h"


#pragma optimize("y", off)
#include "CDisplay.h"
#include "EQMisc.h"   // g_ScreenMode
#include "Packets.h"   // eq_exception, message 0x4148 out
void EQ_Main::ReleaseMerchant()   // 0x0047f11d
{
    eq_exception pkt;   // message 0x4148, sent with oldNum -4 and the g_WaitingForNPC count
    if (MerchantOpen != 0) {
        g_pEqSoundManager->SetMusicSelection(6, 0); // 0x004d54c1
        g_0x00799784 = 0xa;
        g_pEverQuest->SavePC(0, 1, 0x14); // 0x00535eca
        MerchantReady = 0;
        if (g_pBag1->IsActive()) { // 0x0049cdab
            if ((int)g_pBag1->Container != 0)
                (g_pBag1->Container)->isOpen = 0;
            g_pBag1->Deactivate();
            g_pBag1->Container = 0;
        }
        if (g_pBag2->IsActive()) { // 0x0049cdab
            if ((int)g_pBag1->Container != 0)
                (g_pBag1->Container)->isOpen = 0;
            g_pBag2->Deactivate();
            g_pBag2->Container = 0;
        }
        MerchantCloseSent = 1;
        g_pMerchant = 0;
        Deactivate();
        CurrentScreen = PreviousScreen;
        MerchantOpen = 0;
        Activate();
        --g_WaitingForNPC;
        g_pTarget = 0;
        if (g_WaitingForNPC != 0) {
            pkt.oldNum = 0xfffffffc;
            pkt.newNum = g_WaitingForNPC;
            pkt.msg = 5;
            send_message((int)&g_world, OP_ClientError, &pkt, sizeof(pkt), 1);   // 0x0054e51a
        }
        g_WaitingForNPC = 0;
        if (g_0x0063beb0 == 2 && g_ScreenMode != 2) {
            g_ScreenMode = 2;
            NeedsRedraw = 1;
            g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
        }
    }
}
#pragma optimize("y", on)
