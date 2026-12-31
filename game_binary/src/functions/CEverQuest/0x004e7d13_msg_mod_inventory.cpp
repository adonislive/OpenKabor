#include "EQ_Container.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Item.h"
// Test: msg_mod_inventory (0x004e7d13) -

#include <string.h>  // memcpy, strcpy (the real C runtime header)
#include "EQ_PC.h"
#include "EQPlayer.h"
extern "C" {
    extern int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (defined in CEverQuest_data.cpp)

    void __cdecl send_message(int, int, int, int, int);  // 0x0054e51a
}

struct InvPacket {   // message 0x407C: Packets.h's modInven with room for the item (modInven's item is variable-length); modInven's field names
    char target[64];
    char source[64];
    short index;
    unsigned char type;
    unsigned char item[1025];
};



void __cdecl msg_mod_inventory(doPlayer* msg)   // 0x004e7d13; message 0x407B: send our inventory to the player named in msg->source
{
    InvPacket packet;
    modMoney money;   // message 0x4104
    char* targetName;
    int slotIndex;
    int messageSize;
    int bagSlot;

    messageSize = 0;
    if (g_pCharInfo != 0) {
        targetName = msg->source;
        ((int)strcpy((char*)((int)packet.target), (const char*)((int)targetName)));  // 0x005c63c0
        ((int)strcpy((char*)((int)packet.source), g_pSelf->Name));  // 0x005c63c0
        slotIndex = 0;
        do {
            packet.index = (short)slotIndex;
            EQ_Item* itemPtr = g_pCharInfo->Inventory[slotIndex];
            if (itemPtr != 0) {
                char ct = (char)itemPtr->Type;
                packet.type = ct;
                if (ct == 0) {
                    messageSize = 0x1ec;
                    ((int)memcpy((void*)((int)packet.item), (const void*)(g_pCharInfo->Inventory[slotIndex]), (unsigned int)(0x168)));  // 0x005c6c50
                } else if (ct == 1) {
                    messageSize = 0x198;
                    ((int)memcpy((void*)((int)packet.item), (const void*)(g_pCharInfo->Inventory[slotIndex]), (unsigned int)(0x114)));  // 0x005c6c50
                } else if (ct == 2) {
                    messageSize = 0x18c;
                    ((int)memcpy((void*)((int)packet.item), (const void*)(g_pCharInfo->Inventory[slotIndex]), (unsigned int)(0x108)));  // 0x005c6c50
                }
                send_message((int)&g_world, OP_ModInventoryReply, (int)&packet, messageSize, 1);   // 0x0054e51a
                if (packet.type == 1) {
                    bagSlot = 0;
                    EQ_Container* iv = (EQ_Container*)(g_pCharInfo->Inventory[slotIndex]);
                    if (bagSlot < (int)iv->Capacity) {
                        EQ_Item** p = &iv->items[0];
                        do {
                            EQ_Item* sub = *p;
                            if (sub != 0) {
                                char ct2 = (char)sub->Type;
                                packet.type = ct2;
                                packet.index = (short)((slotIndex * 5 + 15) * 2 + bagSlot);
                                if (ct2 == 0) {
                                    messageSize = 0x1ec;
                                    ((int)memcpy((void*)((int)packet.item), (const void*)(*p), (unsigned int)(0x168)));  // 0x005c6c50
                                } else if (ct2 == 2) {
                                    messageSize = 0x18c;
                                    ((int)memcpy((void*)((int)packet.item), (const void*)(*p), (unsigned int)(0x108)));  // 0x005c6c50
                                }
                                send_message((int)&g_world, OP_ModInventoryReply, (int)&packet, messageSize, 1);   // 0x0054e51a
                            }
                            bagSlot++;
                            p++;
                        } while (bagSlot < (int)iv->Capacity);
                    }
                }
            } else {
                packet.type = 0xff;
                send_message((int)&g_world, OP_ModInventoryReply, (int)&packet, 0x84, 1);   // 0x0054e51a
            }
            slotIndex++;
        } while (slotIndex < 0x1e);

        slotIndex = 0;
        do {
            packet.index = (short)(slotIndex + 0x7d0);
            EQ_Item* itemPtr = g_pCharInfo->InventoryBankItem[slotIndex];
            if (itemPtr != 0) {
                char ct = (char)itemPtr->Type;
                packet.type = ct;
                if (ct == 0) {
                    messageSize = 0x1ec;
                    ((int)memcpy((void*)((int)packet.item), (const void*)((int)g_pCharInfo->InventoryBankItem[slotIndex]), (unsigned int)(0x168)));  // 0x005c6c50
                } else if (ct == 1) {
                    messageSize = 0x198;
                    ((int)memcpy((void*)((int)packet.item), (const void*)((int)g_pCharInfo->InventoryBankItem[slotIndex]), (unsigned int)(0x114)));  // 0x005c6c50
                } else if (ct == 2) {
                    messageSize = 0x18c;
                    ((int)memcpy((void*)((int)packet.item), (const void*)((int)g_pCharInfo->InventoryBankItem[slotIndex]), (unsigned int)(0x108)));  // 0x005c6c50
                }
                send_message((int)&g_world, OP_ModInventoryReply, (int)&packet, messageSize, 1);   // 0x0054e51a
                if (packet.type == 1) {
                    bagSlot = 0;
                    EQ_Container* iv = (EQ_Container*)(g_pCharInfo->InventoryBankItem[slotIndex]);
                    if (bagSlot < (int)iv->Capacity) {
                        EQ_Item** p = &iv->items[0];
                        do {
                            EQ_Item* sub = *p;
                            if (sub != 0) {
                                char ct2 = (char)sub->Type;
                                packet.type = ct2;
                                packet.index = (short)((slotIndex * 5 + 1015) * 2 + bagSlot);
                                if (ct2 == 0) {
                                    messageSize = 0x1ec;
                                    ((int)memcpy((void*)((int)packet.item), (const void*)(*p), (unsigned int)(0x168)));  // 0x005c6c50
                                } else if (ct2 == 2) {
                                    messageSize = 0x18c;
                                    ((int)memcpy((void*)((int)packet.item), (const void*)(*p), (unsigned int)(0x108)));  // 0x005c6c50
                                }
                                send_message((int)&g_world, OP_ModInventoryReply, (int)&packet, messageSize, 1);   // 0x0054e51a
                            }
                            bagSlot++;
                            p++;
                        } while (bagSlot < (int)iv->Capacity);
                    }
                }
            } else {
                packet.type = 0xff;
                send_message((int)&g_world, OP_ModInventoryReply, (int)&packet, 0x84, 1);   // 0x0054e51a
            }
            slotIndex++;
        } while (slotIndex < 8);

        ((int)strcpy((char*)((int)money.target), (const char*)((int)targetName)));  // 0x005c63c0
        ((int)strcpy((char*)((int)money.source), g_pSelf->Name));  // 0x005c63c0
        money.type = 1; money.amount = (unsigned int)g_pCharInfo->Platinum;
        send_message((int)&g_world, OP_ModMoneyReply, (int)&money, sizeof(money), 1);   // 0x0054e51a
        money.type = 2; money.amount = (unsigned int)g_pCharInfo->Gold;
        send_message((int)&g_world, OP_ModMoneyReply, (int)&money, sizeof(money), 1);   // 0x0054e51a
        money.type = 3; money.amount = (unsigned int)g_pCharInfo->Silver;
        send_message((int)&g_world, OP_ModMoneyReply, (int)&money, sizeof(money), 1);   // 0x0054e51a
        money.type = 4; money.amount = (unsigned int)g_pCharInfo->Copper;
        send_message((int)&g_world, OP_ModMoneyReply, (int)&money, sizeof(money), 1);   // 0x0054e51a
        money.type = 5; money.amount = (unsigned int)g_pCharInfo->BankPlatinum;
        send_message((int)&g_world, OP_ModMoneyReply, (int)&money, sizeof(money), 1);   // 0x0054e51a
        money.type = 6; money.amount = (unsigned int)g_pCharInfo->BankGold;
        send_message((int)&g_world, OP_ModMoneyReply, (int)&money, sizeof(money), 1);   // 0x0054e51a
        money.type = 7; money.amount = (unsigned int)g_pCharInfo->BankSilver;
        send_message((int)&g_world, OP_ModMoneyReply, (int)&money, sizeof(money), 1);   // 0x0054e51a
        money.type = 8; money.amount = (unsigned int)g_pCharInfo->BankCopper;
        send_message((int)&g_world, OP_ModMoneyReply, (int)&money, sizeof(money), 1);   // 0x0054e51a
    }
}
