#include "EqSoundManager.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "CInventoryWnd.h"
#include "EQPlayer.h"
extern int g_0x00799784; // best guess: g_campExitCode
#include "CMerchantWnd.h"
#include "Packets.h"   // bazaarCmd, message 0x4212 out
#include "CInvSlotMgr.h"
// 0x00426faf CMerchantWnd::Deactivate (301 bytes)
// v1: fix vtable index — v_f0 must be at index 60 (offset 0xf0), not 59 (0xec)
extern "C" int g_0x007d0258;
extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a

#include "CXWnd.h"
#define VF virtual void
#undef VF

#include "CEverQuest.h"
#include "EQMisc.h"   // g_WaitingForNPC


#pragma optimize("y", off)
void CMerchantWnd::Deactivate()   // 0x00426faf
{
    bazaarCmd packetA;   // message 0x4212, type 4: leaving a bazaar merchant
    int count = 80;

    Activated = 0;
    ((CXWnd*)(this))->Show(0, 1); // 0x00572310
    SelectedSlot = 0;

    int walkIdx = 0;
    do {
        if (Items[walkIdx] != 0) {
            ::operator delete((void*)Items[walkIdx]);  // 0x005c63b3
            Items[walkIdx] = 0;
        }
        ++walkIdx;
        --count;
    } while (count != 0);

    g_pEqSoundManager->SetMusicSelection(6, 0); // 0x004d54c1
    g_0x00799784 = 0xa;
    g_pEverQuest->SavePC(0, 1, 0x14); // 0x00535eca

    EQPlayer* merchant = g_pMerchant;
    if (merchant != 0) {
        if ((char)(merchant)->Type == 0) {
            packetA.type = 4;
            packetA.a = (unsigned int)(merchant)->SpawnId;
            packetA.b = (unsigned int)g_pSelf->SpawnId;
            send_message((int)&g_world, OP_Trader, (char*)&packetA, sizeof(packetA), 1);   // 0x0054e51a
        } else {
            struct { short mercId; short selfId; } packetB;   // message 0x4037 (Mac MSG_MERCHANT_GOODBYE). Label: no record for it in Mac, Zeal, MMOBUGS or Server (Server's ShopEnd handler reads nothing); the field names are EQ_Main::ClearItems's, which sends the same message
            packetB.mercId = (short)(merchant)->SpawnId;
            packetB.selfId = (short)g_pSelf->SpawnId;
            send_message((int)&g_world, OP_ShopEnd, (char*)&packetB, sizeof(packetB), 1);   // 0x0054e51a
        }
        g_pMerchant = 0;
    }

    g_pTarget = 0;
    g_WaitingForNPC = 0;

    if (InventoryWasOpen == 0) {
        g_pInventoryWnd->Deactivate();
    }

    g_pInvSlotMgr->SelectSlot(0); // 0x0063d6b4; 0x00423054

    if (MerchantSlotsWnd != 0) {
        MerchantSlotsWnd->SetVScrollPos(0);   // vtable slot 60
    }
}
#pragma optimize("", on)
