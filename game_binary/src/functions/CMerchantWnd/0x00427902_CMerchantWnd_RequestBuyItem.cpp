#include "EQ_Item.h"
#include "StringTable.h"   // the constants this file now names
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <stdlib.h>  // _itoa (the real C runtime header)
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address
// v31: restructure so the send_message-converging cases (trader/shop) are the
// LEADING arms; notify becomes the trailing else. Goal: flip cross-jump anchor to
// trader (backward jump for shop).
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "CEverQuest.h"

extern "C" void send_message(void* world, int opCode, char* data, int size, int flag);   // 0x0054e51a



#pragma optimize("y", off)
#include "EQ_Character.h"
#include "CMerchantWnd.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
extern "C" char g_0x00806154[];   // 0x00806154
void CMerchantWnd::RequestBuyItem(int qty)   // 0x00427902
{
    sell_msg shopMsg;   // message 0x4035: buy from this merchant slot
    bzrBuyMsg traderMsg;   // message 0x4224: buy from this trader
    char buf[512];

    if (g_WaitingForServerAck) return;
    if (!SelectedSlot) return;
    if (!*SelectedSlot) return;
    if (!g_pMerchant) return;
    if (qty < 1) return;
    int slot = InventoryItemSlot - 0x1770;
    if (slot < 0) return;

    int total = g_pCharInfo->TotalOnPerson(); // 0x004bfd92
    int cost = (*SelectedSlot)->ValueBuy(MerchantGreed, qty);   // ValueBuy 0x004cda6f

    EQPlayer* merch = g_pMerchant;
    if (total >= cost && merch != 0) {
        if (merch->Type == 0) {
            traderMsg.bzr_merc_id = (short)merch->SpawnId;
            traderMsg.item_id = (int)(*SelectedSlot)->ID;
            traderMsg.ask_price = cost;
            traderMsg.quantity = (short)qty;
            traderMsg.slot = (short)slot;
            g_WaitingForServerAck++;
            send_message(&g_world, OP_TraderBuy, (char*)&traderMsg, sizeof(traderMsg), 1);   // 0x0054e51a
        } else {
            shopMsg.merchant = (short)merch->SpawnId;
            shopMsg.me = (short)g_pSelf->SpawnId;
            shopMsg.slot = (short)slot;
            shopMsg.quantity = qty;
            g_WaitingForServerAck++;
            send_message(&g_world, OP_ShopPlayerBuy, (char*)&shopMsg, sizeof(shopMsg), 1);   // 0x0054e51a
        }
    } else {
        if (qty == 1) {
            build_token_string_PARAM(buf, (int)(STR_TELLS_YOU_YOU_CANNOT_AFFORD_THE), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (*SelectedSlot)->Name, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        } else {
            char* sbuy = (*SelectedSlot)->ValueSBuy(MerchantGreed, qty);   // ValueSBuy 0x004cdcaa
            build_token_string_PARAM(buf, (int)(STR_TELLS_YOU_I_CHARGE_FOR_BUT), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), sbuy, (char*)(_itoa(qty, g_0x00806154, 10)), (*SelectedSlot)->Name, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* 0x005d65ab */;   // 0x00806154
        }
        g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
    }
}
#pragma optimize("y", on)
