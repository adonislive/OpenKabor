#include "EQ_Container.h"
#include "StringTable.h"   // the constants this file now names
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Equipment.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x0047e0af EQ_Main_SellItem
// __thiscall, this=EBX, RET 8 (itemPtr, sellQuantity)

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "EQMisc.h"
extern "C" void send_message(void* world, int op, void* buf, int size, int flag);  // 0x0054e51a; send_message/OpCode

#include "CEverQuest.h"
#include "EQ_Main.h"




int EQ_Main::SellItem(int* itemPtr, short sellQuantity)   // 0x0047e0af (short: Mac, PPC; was unsigned short)
{
    char chatMessage[512];
    sell_msg packet;   // message 0x4027: sell to this merchant
    int zero = 0;

    EQ_Item* item = (EQ_Item*)*itemPtr;
    if (CanDrop(item, (int)(1)) == 0) {
        build_token_string_PARAM((char*)(chatMessage), (int)(STR_TELLS_YOU_I_AM_NOT_INTERESTED), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x00537d39 */;
        g_pEverQuest->dsp_chat(chatMessage, 0x111, 1); // 0x00537f99
        return 0;
    }
    if (MerchantReady != zero && g_WaitingForServerAck == zero) {
        if (item->Type == 1) {
            int numSlots = ((EQ_Container*)item)->Capacity;
            for (int i = 0; i < numSlots; i++) {
                if ((int)((EQ_Container*)item)->items[i] != zero) {
                    build_token_string_PARAM((char*)(chatMessage), (int)(STR_TELLS_YOU_SORRY_BUT_YOURE_GOING), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x00537d39 */;
                    g_pEverQuest->dsp_chat(chatMessage, 0x111, 1); // 0x00537f99
                    return 0;
                }
            }
        }
        MerchantReady = zero;
        g_WaitingForServerAck++;
        NeedsRedraw = 1;
        int stackCount;
        if (IsStackable(item) != 0) {   // 0x004f0bd4
            stackCount = ((int)((EQ_Equipment*)item)->StackCount - 1) /
                         (int)((EQ_Equipment*)item)->MaxCharges + 1;
        } else {
            stackCount = 0;
        }
        packet.merchant = g_pMerchant->SpawnId;
        packet.me = g_pSelf->SpawnId;
        packet.quantity = stackCount;
        packet.slot = sellQuantity;
        send_message(&g_world, OP_ShopPlayerSell, &packet, sizeof(packet), 1);   // 0x0054e51a
        *itemPtr = (int)item;
        return 1;
    }
    build_token_string_PARAM((char*)(chatMessage), (int)(STR_TELLS_YOU_WHOA_HOLD_YOUR_HORSES), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x00537d39 */;
    g_pEverQuest->dsp_chat(chatMessage, 0x111, 1); // 0x00537f99
    return 0;
}
