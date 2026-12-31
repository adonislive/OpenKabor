#include "EQ_Bag.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EqSoundManager.h"
#include "EQ_Container.h"
#include "EQPlayer.h"
extern int g_0x0063beb0; // oldScreenMode
extern int g_0x00799784; // g_campExitCode
// 0x0047f2bd EQ_Main_ReleaseLoot

extern "C" int g_0x007d0258;  // g_characterStatusEffect
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void send_message(int world, int opcode, void* buf, int len, int last);   // 0x0054e51a

#include "EQ_Overlay.h"
#include "EQ_Main.h"
#include "CEverQuest.h"


#include "CDisplay.h"
#include "EQMisc.h"   // g_ScreenMode
#include "Packets.h"   // eq_exception, message 0x4148 out
void EQ_Main::ReleaseLoot()   // 0x0047f2bd
{
    int zero = 0;
    if (g_pEQMain->LootOpen != zero) {
        g_pEqSoundManager->SetMusicSelection(5, zero); // 0x004d54c1
        g_pTarget = (EQPlayer*)zero;
        g_pCorpse = (EQPlayer*)zero;
        LootCloseSent = 1;
        g_0x00799784 = 0xb;
        g_pEverQuest->SavePC(zero, 1, 0x15); // 0x00535eca
        LootReady = zero;
        if (g_pBag1->IsActive()) { // 0x0049cdab
            EQ_Container* p = g_pBag1->Container;
            if ((int)p != zero)
                p->isOpen = (char)zero;
            g_pBag1->Deactivate();
            g_pBag1->Container = (EQ_Container*)zero;
        }
        if (g_pBag2->IsActive()) { // 0x0049cdab
            EQ_Container* p = g_pBag1->Container;
            if ((int)p != zero)
                p->isOpen = (char)zero;
            g_pBag2->Deactivate();
            g_pBag2->Container = (EQ_Container*)zero;
        }
        g_pControlledPlayer->ChangeStance(0x64); // 0x0050be3c
        Deactivate();
        CurrentScreen = PreviousScreen;
        LootOpen = zero;
        Activate();
        if (--g_WaitingForNPC != zero) {
            eq_exception packet;   // message 0x4148, sent with oldNum -4 and the g_WaitingForNPC count
            packet.oldNum = 0xfffffffc;
            packet.newNum = g_WaitingForNPC;
            packet.msg = 6;
            send_message((int)&g_world, OP_ClientError, &packet, sizeof(packet), 1);   // 0x0054e51a
        }
        g_WaitingForNPC = zero;
        if (g_0x0063beb0 == 2 && g_ScreenMode != 2) {
            g_ScreenMode = 2;
            NeedsRedraw = 1;
            g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
        }
    }
}
