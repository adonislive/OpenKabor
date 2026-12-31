#include "CDisplay.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <string.h>  // _stricmp (the real C runtime header)
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address
// 0x00426b02 CLootWnd::RequestLootSlot(int, bool)

extern "C" void __cdecl send_message(int, int, char*, int, int);   // 0x0054e51a
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "EQMisc.h"

#include "CEverQuest.h"

#include "StringTable.h"


// 0x00426b02 CLootWnd_RequestLootSlot
#include "CLootWnd.h"
#include "CConfirmationDialog.h"
void CLootWnd::RequestLootSlot(int slot, bool autoLoot)   // 0x00426b02
{
    int zero = 0;
    loot_msg pkt;   // message 0x40A0

    if (g_pDisplay->CursorMoneyType != zero) return;
    if ((int)g_pCharInfo->Inventory[0] != zero) return;
    if (slot < zero) return;
    if (slot > 30) return;
    if ((int)Item[slot] == zero) return;

    int mode = g_LootNoDrop;
    if (mode > 2 || mode < zero)
        g_LootNoDrop = zero;

    EQPlayer* corpse = g_pCorpse;
    pkt.target = (short)(corpse)->SpawnId;
    pkt.me = (short)g_pSelf->SpawnId;
    pkt.slot = (short)ItemSlotIndex[slot];
    pkt.autoInven = autoLoot != 0;

    char* stripped = g_pEverQuest->stripName(corpse->Name); // 0x00537e4b
    if (_stricmp(g_pSelf->Name, (const char *)((int)stripped)) == zero) goto send_loot;  // 0x005ca3d0
    if (CanDrop(Item[slot], zero) != zero) goto send_loot;

    mode = g_LootNoDrop;
    if (mode == 2) goto send_loot;
    if (mode == zero) goto confirm;
    if (g_pCharInfo->can_use_item(Item[slot]) != zero) goto send_loot; // 0x004bb8e8

confirm:
    if (g_pConfirmationDialog->Activated != zero) return;   // 0x0063d5d4
    g_pConfirmationDialog->LootPacket = pkt;   // 0x0063d5d4
    {
        char* str = g_pStringTable->getString(STR_ARE_YOU_SURE_YOU_WISH_TO_LOOT, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pConfirmationDialog->Activate(0x16, 0x4e20, str); // 0x0063d5d4; 0x00415a80
    }
    return;

send_loot:
    g_WaitingForServerAck++;
    send_message((int)&g_world, OP_LootItem, (char*)&pkt, 0xc, 1);   // 0x0054e51a
}
