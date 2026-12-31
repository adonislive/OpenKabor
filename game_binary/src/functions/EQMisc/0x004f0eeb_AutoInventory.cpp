#include "EqSoundManager.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CDisplay.h"
#include "EQ_Item.h"
class EQ_PC;
// 0x004f0eeb AutoInventory

extern "C" int g_0x005fba28;
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "EQMisc.h"
extern "C" int send_message(int world, int op, int* buf, int size, int flag);  // 0x0054e51a; send_message/OpCode
extern "C" int GetTextureSlot(int slotId);                                 // 0x004f0c1f; GetTextureSlot
int __cdecl AutoGenInventory(EQ_PC* pEQ, int* ppItem, short n, int);   // definer's C++ declaration; 0x004f15cb

#include "CEverQuest.h"
#include "EQ_PC.h"

#pragma optimize("y", off)

void __cdecl AutoInventory(EQ_PC* charInfo, EQ_Item** cursorPtr, short contextData)   // 0x004f0eeb
{
    int item;
    moveItem buf;   // message 0x412C
    int self;

    item = (int)*cursorPtr;
    if (g_pDisplay->CursorMoneyType != 0)
        return;
    if (cursorPtr == 0)
        return;
    self = (int)charInfo;
    if (self == 0)
        return;

    if (IsStackable((EQ_Item*)item) != 0) {   // 0x004f0bd4
        EQ_Item** slotItemPtr = &((EQ_PC*)self)->Inventory[21];
        int slotIndex = 0x15;
        do {
            if (item != 0
                && CanItemEquipInSlot((EQ_PC*)(self), (unsigned int)((int)((EQ_Item*)item)->EquipableSlots), (short)(slotIndex), (EQ_Item*)(item)) != 0
                && ((EQ_PC*)self)->can_use_item((EQ_Item*)item) != 0 // 0x004bb8e8
                && *slotItemPtr != 0
                && (*slotItemPtr)->ID == ((EQ_Item*)item)->ID) {
                SwapCombine((EQ_Item**)(&item), slotItemPtr, contextData, (short)(slotIndex));
            }
            slotIndex--;
            slotItemPtr--;
        } while ((short)slotIndex >= 1);
    }

    if (item != 0) {
        if (((EQ_Item*)item)->Type == 0) {
            int j = 0x15;
            do {
                if (item != 0
                    && CanItemEquipInSlot((EQ_PC*)(self), (unsigned int)((int)((EQ_Item*)item)->EquipableSlots), (short)(j), (EQ_Item*)(item)) != 0
                    && ((EQ_PC*)self)->can_use_item((EQ_Item*)item) != 0) { // 0x004bb8e8
                    EQ_Item** slot = &((EQ_PC*)self)->Inventory[(short)j];
                    if (*slot == 0) {
                        if ((short)j < 0x16)
                            g_pEqSoundManager->WavePlay(0x92, 0); // 0x004d518b
                        g_pDisplay->HandleMaterial((EQ_PC*)self, j, (EQ_Equipment*)item, (EQ_Equipment*)*slot); // 0x004a28b0
                        *(int*)slot = item;
                        buf.from = contextData;
                        buf.to = (short)j;
                        buf.qty = 0;
                        send_message((int)&g_world, OP_MoveItem, (int*)&buf, sizeof(buf), 1);   // 0x0054e51a
                        item = 0;
                        if ((short)j == 0xd) {
                            if (((EQ_PC*)self)->SpawnInfo != 0)
                                g_pDisplay->UpdateItemSlot( // 0x004a9e55
                                    ((EQ_PC*)self)->SpawnInfo, GetTextureSlot(0xd),   // 0x004f0c1f
                                    (int)((EQ_PC*)self)->Inventory[13]->IDFile);
                            if (((EQ_PC*)self)->Inventory[14] != 0) {
                                if (((EQ_PC*)self)->SpawnInfo != 0)
                                    g_pDisplay->UpdateItemSlot( // 0x004a9e55
                                        ((EQ_PC*)self)->SpawnInfo, GetTextureSlot(0xe),   // 0x004f0c1f
                                        (int)((EQ_PC*)self)->Inventory[14]->IDFile);
                            } else if (((EQ_PC*)self)->SpawnInfo != 0) {
                                g_pDisplay->UpdateItemSlot( // 0x004a9e55
                                    ((EQ_PC*)self)->SpawnInfo, GetTextureSlot(0xe),   // 0x004f0c1f
                                    (int)&g_0x005fba28);
                            }
                        } else if ((short)j == 0xe) {
                            if (((EQ_PC*)self)->SpawnInfo != 0)
                                g_pDisplay->UpdateItemSlot( // 0x004a9e55
                                    ((EQ_PC*)self)->SpawnInfo, GetTextureSlot(0xe),   // 0x004f0c1f
                                    (int)((EQ_PC*)self)->Inventory[14]->IDFile);
                            if (((EQ_PC*)self)->Inventory[13] != 0) {
                                if (((EQ_PC*)self)->SpawnInfo != 0)
                                    g_pDisplay->UpdateItemSlot( // 0x004a9e55
                                        ((EQ_PC*)self)->SpawnInfo, GetTextureSlot(0xd),   // 0x004f0c1f
                                        (int)((EQ_PC*)self)->Inventory[13]->IDFile);
                            } else if (((EQ_PC*)self)->SpawnInfo != 0) {
                                g_pDisplay->UpdateItemSlot( // 0x004a9e55
                                    ((EQ_PC*)self)->SpawnInfo, GetTextureSlot(0xd),   // 0x004f0c1f
                                    (int)&g_0x005fba28);
                            }
                        }
                        UpdateLight((EQ_PC*)(self));
                    }
                }
                j--;
            } while ((short)j >= 1);
        }
        if (item != 0) {
            AutoGenInventory((EQ_PC*)self, &item, contextData, 0);   // 0x004f15cb
            goto L_1171;
        }
    }
    g_pEverQuest->SetAutoFlags(); // 0x00528b1e
L_1171:
    *cursorPtr = (EQ_Item*)item;
    if (((EQ_PC*)self)->Inventory[0] == 0)
        g_pDisplay->CursorHasItem = 0;
    else
        g_pDisplay->CursorHasItem = 1;
    g_pEverQuest->SetOverlaysRedraw(0); // 0x00528b83
}
