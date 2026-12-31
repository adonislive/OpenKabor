#include "EQ_Bag.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Book.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "CQuantityWnd.h"
#include "CNoteWnd.h"
#include "CBookWnd.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <string.h>  // strcmp (the real C runtime header)
extern int g_0x00799784; // campExitCode
// Test: msg_del_inventory (0x004e7ab9) - 602B target, __cdecl, EBX=zero ESI=loop

extern "C" {
    // each "extern" line below that names a data file is defined there
    extern unsigned char g_0x008092d8;   // is_new_ui (CEverQuest_data.cpp)
#pragma bss_seg(".datz$0063d5ec")
extern "C" { CBookWnd* g_0x0063d5ec; }   // 0x0063d5ec zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063d5e4")
extern "C" { CNoteWnd* g_0x0063d5e4; }   // 0x0063d5e4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063d6b8")
class CContainerMgr;
extern "C" { CContainerMgr* g_0x0063d6b8; }   // 0x0063d6b8 zero-fill: placed by its section name; g_pContainerMgr (CContainerMgr.h); the header does not declare it: declared there, this file's code changes (measured)
#pragma bss_seg()
    extern int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (CEverQuest_data.cpp)


    void __cdecl send_message(int, int, int, int, int); // 0x0054e51a; send_message
}

#include "CContainerMgr.h"
#include "CEverQuest.h"
#include "EQMisc.h"   // UpdateLight 0x004f0c7b
#include "Packets.h"   // doPlayer, message 0x407D in

#define VF virtual void
#undef VF

void __cdecl msg_del_inventory(doPlayer* msg)   // 0x004e7ab9; message 0x407D: our inventory is cleared when msg->target is us
{
    if (g_pCharInfo == 0)
        return;
    EQPlayer* self = g_pSelf;
    if (self == 0)
        return;
    if (strcmp(msg->target, self->Name) != 0)  // 0x005c6940
        return;

    if (g_bNewUI != 0) {
        if (g_pQuantityWnd->Activated != 0)   // 0x0063d658
            g_pQuantityWnd->Deactivate();   // 0x0063d658
        if (g_pBookWnd->Activated != 0)   // 0x0063d5ec
            g_pBookWnd->Deactivate();   // 0x0063d5ec
        if (g_pNoteWnd->Activated != 0)   // 0x0063d5e4
            g_pNoteWnd->Deactivate();   // 0x0063d5e4
        g_pContainerMgr->CloseAllContainers();   // 0x0063d6b8; 0x00416a43 (result unused)
    } else {
        if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
            g_pHSlider2->Deactivate();
        if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
            g_pHSlider->Cancelled = 1;
            g_pHSlider->Deactivate();
        }
        if (g_pBag2->Active != 0) {
            (g_pBag2->Container)->isOpen = 0;
            g_pBag2->Deactivate();
            g_pBag2->Container = 0;
        }
        if (g_pBag1->Active != 0) {
            (g_pBag1->Container)->isOpen = 0;
            g_pBag1->Deactivate();
            g_pBag1->Container = 0;
        }
        if (g_pBook->Active != 0) {
            g_pBook->Deactivate();
            g_pBook->Item = 0;
        }
    }

    g_pEverQuest->UpdateMyAppearance(); // 0x0053dabf

    int i = 0;
    do {
        if (((void*)g_pCharInfo->Inventory[i]) != 0) {
            ::operator delete(((void*)g_pCharInfo->Inventory[i]));  // 0x005c63b3
            g_pCharInfo->Inventory[i] = 0;
        }
        i++;
    } while (i <= 29);

    UpdateLight(g_pCharInfo);

    i = 0;
    do {
        if (((void*)g_pCharInfo->InventoryBankItem[i]) != 0) {
            ::operator delete(((void*)g_pCharInfo->InventoryBankItem[i]));  // 0x005c63b3
            g_pCharInfo->InventoryBankItem[i] = 0;
        }
        i++;
    } while (i < 8);

    g_pCharInfo->Gold = 0;
    g_pCharInfo->Platinum = 0;
    g_pCharInfo->Silver = 0;
    g_pCharInfo->Copper = 0;
    g_pCharInfo->BankGold = 0;
    g_pCharInfo->BankCopper = 0;
    g_pCharInfo->BankSilver = 0;
    g_pCharInfo->BankPlatinum = 0;
    g_pDisplay->CursorHasItem = 0;
    g_pDisplay->CursorMoneyType = 0;
    g_pCharInfo->CursorGold = 0;
    g_pCharInfo->CursorPlatinum = 0;
    g_pCharInfo->CursorSilver = 0;
    g_pCharInfo->CursorCopper = 0;
    g_0x00799784 = 0x10;
    send_message((int)&g_world, OP_DeleteInventoryReply, 0, 0, 1);   // 0x0054e51a
}
