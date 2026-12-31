#include "EQ_Item.h"
#include "Packets.h"   // moveItem, message 0x412C
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"
// B2: B1's dual-IV for-loop (which GLUED loop2) + A2's shared retitem join
// (goto retitem / fallthrough) so itemAdded cannot be const-folded out of [ebp-1].
class EQ_Item;
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" void __cdecl send_message(int, int, char*, int, int);   // 0x0054e51a

// 0x004e0625 AddItemToLimboBuffer
// PPC names it, AddItemToLimboBuffer(EQ_Item*, unsigned char); ours was AddItemToLimbo (file msg_move_item_, no label
// line). It adds an item to the limbo list unless asked to skip a duplicate.
char __cdecl AddItemToLimboBuffer(EQ_Item* itemPtr, unsigned char checkForDuplicates)   // 0x004e0625
{
    moveItem packet;
    char itemAdded = 0;
    int idx;
    EQ_Item** p;
    EQ_PC* ci;     int container, h;
    if (itemPtr == 0)
        goto ret0;
    if (checkForDuplicates == 0) {
        ci = g_pCharInfo;
        if (ci != 0) {
            container = (int)ci->Inventory[0];
            if (container != 0
                && (unsigned short)itemPtr->ID == (unsigned short)((EQ_Item*)container)->ID)
                goto send;
        }
        for (p = g_LimboItems; (int)p < (int)(g_LimboItems + 36); p++) {
            h = (int)*p;
            if (h != 0 && ((EQ_Item*)h)->EquipSlot < 0x7530
                && (unsigned short)((EQ_Item*)h)->ID == (unsigned short)itemPtr->ID)
                goto send;
        }
    }
    idx = 0;
    for (p = g_LimboItems; (int)p < (int)(g_LimboItems + 36); p++, idx++) {
        if (*p == 0)
            goto foundempty;
    }
    goto retitem;
foundempty:
    g_LimboItems[idx] = itemPtr;
    itemAdded = 1;
retitem:
    return itemAdded;
send:
    packet.from = (int)itemPtr->EquipSlot;
    packet.to = -1;
    packet.qty = 0;
    send_message((int)&g_world, OP_MoveItem, (char*)&packet, 0xc, 1);   // 0x0054e51a
ret0:
    return 0;
}
