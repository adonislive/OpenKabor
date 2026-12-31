#include "CMerchantWnd.h"
#include "StringTable.h"   // the constants this file now names
#include "CButtonWnd.h"
#include "EQ_Equipment.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x00427735 CMerchantWnd_DisplayBuyOrSellPrice

#include "EQ_Item.h"


#include "CEverQuest.h"

#include "EQMisc.h"



#pragma optimize("y", off)
void CMerchantWnd::DisplayBuyOrSellPrice(bool isBuy, EQ_Item* item)   // 0x00427735
{
    int zero = 0;

    if (SellButton != 0) {
        SellButton->IsEnabled = 1;
    }
    if (((EQ_Equipment*)item) == 0) return;

    char buf[512];
    int priceStr;
    int charPrice;
    int firstMessageId;
    int secondMessageId;

    if (isBuy) {
        priceStr = (int)((EQ_Item*)((EQ_Equipment*)item))->ValueSBuy(MerchantGreed, 1);   // ValueSBuy 0x004cdcaa
        firstMessageId = 0xfb4;
        secondMessageId = 0xfb3;
        EQ_PC* ci = g_pCharInfo;
        int p = ci->Platinum;
        int g = ci->Gold;
        int s = ci->Silver;
        int c = ci->Copper;
        charPrice = ((p * 10 + g) * 10 + s) * 10 + c;
        if (BuyButton != 0) {
            if (((EQ_Item*)((EQ_Equipment*)item))->ValueBuy(MerchantGreed, 1) > charPrice) {   // ValueBuy 0x004cda6f
                BuyButton->IsEnabled = 0;
            } else {
                BuyButton->IsEnabled = 1;
            }
        }
    } else {
        priceStr = (int)((EQ_Item*)((EQ_Equipment*)item))->ValueSSell(MerchantGreed, 1);   // ValueSSell 0x004cdb0f
        firstMessageId = 0x2efa;
        secondMessageId = 0x2efb;
        if (SellButton != 0) {
            if (((EQ_Equipment*)item)->NoRent != 0 &&
                CanDrop((EQ_Item*)((EQ_Item*)(((EQ_Equipment*)item))), zero) != 0 &&
                ((EQ_Item*)((EQ_Equipment*)item))->ValueSell(MerchantGreed, 1) >= 1) {   // ValueSell 0x004cdac6
                SellButton->IsEnabled = 1;
            } else {
                SellButton->IsEnabled = 0;
            }
        }
    }

    if (((EQ_Equipment*)item)->Type == 0) {
        if (isBuy && ((EQ_Equipment*)item)->Skill == 0x27) {
            build_token_string_PARAM((char*)(buf), (int)(STR_TELLS_YOU_THATLL_BE_FOR_THE_AND), (char*)((int)(g_pEverQuest->trimName(g_pMerchant->Name))), (char*)(priceStr), ((EQ_Equipment*)item)->Name, (char*)((int)((EQ_Item*)((EQ_Equipment*)item))->ValueSRent()), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */ /* ValueSRent 0x004cde45 */;
            g_pEverQuest->dsp_chat(buf, 0x113, 1); // 0x00537f99
            return;
        }
        if (IsStackable(((EQ_Equipment*)item)) != 0) {   // 0x004f0bd4
            build_token_string_PARAM((char*)(buf), firstMessageId, (char*)((int)(g_pEverQuest->trimName(g_pMerchant->Name))), (char*)(priceStr), ((EQ_Equipment*)item)->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
            g_pEverQuest->dsp_chat(buf, 0x113, 1); // 0x00537f99
            return;
        } else {
            build_token_string_PARAM((char*)(buf), secondMessageId, (char*)((int)(g_pEverQuest->trimName(g_pMerchant->Name))), (char*)(priceStr), ((EQ_Equipment*)item)->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
            g_pEverQuest->dsp_chat(buf, 0x113, 1); // 0x00537f99
            return;
        }
    }

    build_token_string_PARAM((char*)(buf), secondMessageId, (char*)((int)(g_pEverQuest->trimName(g_pMerchant->Name))), (char*)(priceStr), ((EQ_Equipment*)item)->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
    g_pEverQuest->dsp_chat(buf, 0x113, 1); // 0x00537f99
}
#pragma optimize("", on)
