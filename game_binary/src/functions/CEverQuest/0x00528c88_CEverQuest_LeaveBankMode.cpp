#include "EQ_Bag.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQ_Main.h"
#include "EqSoundManager.h"
#include "CBankWnd.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
extern int g_0x0063beb0; // best guess: oldScreenMode_ptr
extern int g_0x00799784; // best guess: g_campExitCode
// 0x00528c88 CEverQuest::LeaveBankMode

extern "C" {
void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a; SendMsg

    // the 9 "extern" lines below were definitions here (link duplicates); the one definition is in the named data file
    extern unsigned char g_0x008092d8;   // CEverQuest_data.cpp
    extern int g_0x007d0258;   // CEverQuest_data.cpp
}


#include "CEverQuest.h"


#pragma optimize("y", off)
#include "CDisplay.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "Packets.h"   // eq_exception, message 0x4148 out
void CEverQuest::LeaveBankMode(bool flag)   // 0x00528c88
{
    char buf[256];
    eq_exception errorPacket;   // message 0x4148, sent with oldNum -4 and the remaining g_WaitingForNPC count when the bank closes
    if (g_bNewUI) {
        g_pBankWnd->Deactivate(flag);   // 0x0063d654; 0x00404877 (Deactivate(bool), not its overload Deactivate() 0x00404954)
        return;
    }
    g_pEqSoundManager->SetMusicSelection(3, 0); // 0x004d54c1
    g_pEQMain->Deactivate();   // vtable slot 2
    g_pEQMain->CurrentScreen = g_pEQMain->PreviousScreen;
    g_pEQMain->BankOpen = 0;
    g_pEQMain->Activate();   // vtable slot 1
    g_0x00799784 = 1;
    g_pEverQuest->SavePC(0, 1, 25); // 0x00535eca
    if (--g_WaitingForNPC) {
        errorPacket.oldNum = 0xfffffffc;
        errorPacket.newNum = g_WaitingForNPC;
        errorPacket.msg = 1;
        send_message((int)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
    }
    g_WaitingForNPC = 0;
    if (flag) {
        build_token_string_PARAM(buf, (int)(STR_TELLS_YOU_COME_BACK_SOON), (char*)(g_pEverQuest->trimName(g_pBanker->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        g_pEverQuest->dsp_chat(buf); // 0x005380fd
    }
    g_pBanker = 0;
    if (g_pBag2->Active) {
        (g_pBag2->Container)->isOpen = 0;
        g_pBag2->Deactivate();
        g_pBag2->Container = 0;
    }
    if (g_pBag1->Active) {
        (g_pBag1->Container)->isOpen = 0;
        g_pBag1->Deactivate();
        g_pBag1->Container = 0;
    }
    if (g_0x0063beb0 == 2) {
        g_ScreenMode = 2;
        if (g_pEQMain)
            g_pEQMain->NeedsRedraw = 1;
        g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
    }
}
#pragma optimize("y", on)
