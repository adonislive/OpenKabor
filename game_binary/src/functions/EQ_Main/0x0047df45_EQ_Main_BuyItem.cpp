#include "EQ_Item.h"
#include "StringTable.h"   // the constants this file now names
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <stdlib.h>  // _itoa (the real C runtime header)
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x0047df45 EQ_Main_BuyItem
// __thiscall, this=ESI, RET 4, quantity in EBX

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" int g_0x00806154;   // numBuffer


#include "EQ_Main.h"

#include "CEverQuest.h"



extern "C" void send_message(void* world, int op, void* buf, int size, int flag);  // 0x0054e51a; send_message/OpCode

#include "EQ_Character.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void EQ_Main::BuyItem(int quantity)   // 0x0047df45 (int: Mac, PPC; was unsigned int)
{
    char chatMessage[512];
    sell_msg packet;   // message 0x4035: buy from this merchant slot

    int zero = 0;

    if (quantity < 1)
        return;

    int playerMoney = g_pCharInfo->TotalOnPerson(); // 0x004bfd92
    int itemPrice = (*SelectedItem)->ValueBuy(   // ValueBuy 0x004cda6f
        g_pEQMain->PriceRate, quantity);

    if (playerMoney < itemPrice || g_pMerchant == (EQPlayer*)zero) {
        if (quantity < 2) {
            build_token_string_PARAM((char*)(chatMessage), (int)(STR_TELLS_YOU_YOU_CANNOT_AFFORD_THE), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (*SelectedItem)->Name, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x00537d39 */;
        } else {
            char* itemName = (*SelectedItem)->ValueSBuy(   // ValueSBuy 0x004cdcaa
                g_pEQMain->PriceRate, quantity);
            build_token_string_PARAM((char*)(chatMessage), (int)(STR_TELLS_YOU_I_CHARGE_FOR_BUT), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), itemName, (char*)(_itoa(quantity, (char*)(&g_0x00806154), 10)), (*SelectedItem)->Name, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x00537d39 */ /* 0x005d65ab */;
        }
        g_pEverQuest->dsp_chat(chatMessage, 0x111, 1); // 0x00537f99
    } else {
        MerchantReady = zero;
        NeedsRedraw = 1;
        packet.merchant = g_pMerchant->SpawnId;
        packet.me = g_pSelf->SpawnId;
        packet.quantity = quantity;
        packet.slot = (char)SelectedItemIndex;
        g_WaitingForServerAck++;
        send_message(&g_world, OP_ShopPlayerBuy, &packet, sizeof(packet), 1);   // 0x0054e51a
    }
}
