#include "CMerchantWnd.h"
#include "StringTable.h"   // the constants this file now names
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x00427c83 CMerchantWnd::RequestSellItem member fn, ECX=this, RET 4
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "EQMisc.h"
extern "C" void send_message(int world, int opcode, void* packet, int size, int flag);   // 0x0054e51a

#include "CEverQuest.h"


void CMerchantWnd::RequestSellItem(int quantity)   // 0x00427c83
{
    int zero = 0;
    char buffer[512];
    sell_msg packet;   // message 0x4027: sell to this merchant

    EQ_Item** pSlot = SelectedSlot;
    if (pSlot == (EQ_Item**)zero) return;
    EQ_Item* item = *pSlot;
    if (item == (EQ_Item*)zero) return;
    EQPlayer* merchant = g_pMerchant;
    if (merchant == (EQPlayer*)zero) return;
    if (quantity < 1) return;
    int slotId = InventoryItemSlot;
    if (slotId < zero) return;
    if (slotId > 0x14a) return;

    goto dispatch;

nodrop:
    build_token_string_PARAM((char*)(buffer), (int)(STR_TELLS_YOU_I_AM_NOT_INTERESTED), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)); // 0x00537d39
    g_pEverQuest->dsp_chat(buffer, 0x111, 1); // 0x00537f99
    return;

occupied:
    build_token_string_PARAM((char*)(buffer), (int)(STR_TELLS_YOU_SORRY_BUT_YOURE_GOING), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)); // 0x00537d39
    g_pEverQuest->dsp_chat(buffer, 0x111, 1); // 0x00537f99
    return;

dispatch:
    if (g_WaitingForServerAck != zero) {
        build_token_string_PARAM((char*)(buffer), (int)(STR_TELLS_YOU_WHOA_HOLD_YOUR_HORSES), (char*)(g_pEverQuest->trimName(merchant->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)); // 0x00537d39
        g_pEverQuest->dsp_chat(buffer, 0x111, 1); // 0x00537f99
        return;
    }
    if (CanDrop(item, (int)(1)) == zero) goto nodrop;

    if (item->Type == 1) {
        int numSlots = ((EQ_Container*)item)->Capacity;
        int i = zero;
        if (numSlots > zero) {
            EQ_Item** pSlots = ((EQ_Container*)item)->items;
            while (i < numSlots) {
                if ((int)*pSlots != zero) goto occupied;
                i++;
                pSlots++;
            }
        }
    }

    g_WaitingForServerAck++;
    packet.merchant = (short)g_pMerchant->SpawnId;
    packet.me = (short)g_pSelf->SpawnId;
    packet.slot = (short)slotId;
    packet.quantity = quantity;
    send_message((int)&g_world, OP_ShopPlayerSell, &packet, sizeof(packet), 1);   // 0x0054e51a
}
