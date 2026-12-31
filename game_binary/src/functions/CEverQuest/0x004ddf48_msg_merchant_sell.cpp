#include "EQ_HSlider2.h"
#include "Packets.h"   // sell_msg, message 0x4027
#include "EQ_HSlider.h"
#include "EqSoundManager.h"
#include "CDisplay.h"
#include "EQ_Container.h"
#include "CMerchantWnd.h"
#include "EQ_Equipment.h"
#include "EQPlayer.h"
#include <time.h>  // time (the real C runtime header)
extern int g_0x00798730; // g_currentZoneTime
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x004ddf48 msg_merchant_sell
// __cdecl void(int messageId, int opCode, int packetData), 0-cache EBX, float math
// Twin: 0x004e56d1 msg_merchant_buy (sibling buy)

#include "EQMisc.h"
extern "C" {
    // each "extern" line below that names a data file is defined there
    extern unsigned char g_0x008092d8;   // is_new_ui (CEverQuest_data.cpp)
    /* g_0x007f9574_raw removed: the address's definition is elsewhere */ // EQ_Main_ClassicUI (raw alias)
    /* g_0x007f94e8_raw removed: the address's definition is elsewhere */ // CharInfo (raw addr alias)
    int  g_0x00798708[]; // g_timerArray
    int  g_0x007986e0[]; // g_timeArray
    char g_0x005fba28[]; // weather/empty string

    int  __cdecl GetTextureSlot(short);   // 0x004f0c1f; GetTextureSlot

}

#include "EQ_PC.h"
#include "EQ_Main.h"

#include "EQ_Item.h"
#include "CEverQuest.h"

#include "StringTable.h"


struct BagSub { int bag; int sub; };
static __inline BagSub unpackSlot(int packed)
{
    BagSub bs;
    bs.bag = packed / 10;
    bs.sub = packed % 10;
    return bs;
}

#pragma optimize("y", off)
void __cdecl msg_merchant_sell(int messageId, int opCode, sell_msg* msg)   // 0x004ddf48; message 0x4027
{
    EQ_Item** p;
    int itemQuantity;
    int containerCount;
    int item;
    char messageBuffer[256];
    char* merchantName;
    char* valStr;
    char* errBuf;
    int errColor;
    short slotIndex;
    int s;

    if (g_bNewUI != 0) {
        g_pMerchantWnd->FinishSellingItem(msg);   // 0x0063d664
        return;
    }
    if (g_pEQMain == 0)
        return;

    if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
        g_pHSlider2->Deactivate();
    if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
        g_pHSlider->Cancelled = 1;
        g_pHSlider->Deactivate();
    }
    g_pEQMain->NeedsRedraw = 1;

    if (msg == 0 || (slotIndex = msg->slot) < 0) {
        if (g_pMerchant == 0)
            build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_IM_NOT_INTERESTED_IN_BUYING_THAT_AT), (char*)(g_pStringTable->getString(STR_THE_MERCHANT, 0)), (char*)0, 0, 0, 0, 0, 0, 0, 0) /* 0x00550efe */;   // 0x007f9490
        else
            build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_IM_NOT_INTERESTED_IN_BUYING_THAT_AT), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        g_pEverQuest->dsp_chat((char*)((int)messageBuffer), 0x113, 1); // 0x00537f99
        goto epilogue;
    }
    if (slotIndex < 0x1e) {
        item = (int)g_pCharInfo->Inventory[slotIndex];
        if (item != 0) {
            if (IsStackable((EQ_Item*)item) != 0) {   // 0x004f0bd4
                itemQuantity = ((int)(unsigned char)((EQ_Equipment*)g_pCharInfo->Inventory[msg->slot])->StackCount - 1)
                             / (int)(char)((EQ_Equipment*)g_pCharInfo->Inventory[msg->slot])->MaxCharges + 1;
                if (g_pMerchant == 0)
                    build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)(((EQ_Item*)(g_pCharInfo->Inventory[msg->slot]))
                            ->ValueSSell(g_pEQMain->PriceRate, itemQuantity)), (char*)(g_pStringTable->getString(STR_THE_MERCHANT, 0)), g_pCharInfo->Inventory[msg->slot]->Name, 0, 0, 0, 0, 0, 0) /* ValueSSell 0x004cdb0f */ /* 0x00550efe */;   // 0x007f9490
                else
                    build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)(((EQ_Item*)(g_pCharInfo->Inventory[msg->slot]))
                            ->ValueSSell(g_pEQMain->PriceRate, itemQuantity)), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), g_pCharInfo->Inventory[msg->slot]->Name, 0, 0, 0, 0, 0, 0) /* ValueSSell 0x004cdb0f */ /* 0x00537d39 */;
            } else {
                itemQuantity = 1;
                if (g_pMerchant == 0)
                    build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)(((EQ_Item*)(g_pCharInfo->Inventory[msg->slot]))
                            ->ValueSSell(g_pEQMain->PriceRate, itemQuantity)), (char*)(g_pStringTable->getString(STR_THE_MERCHANT, 0)), g_pCharInfo->Inventory[msg->slot]->Name, 0, 0, 0, 0, 0, 0) /* ValueSSell 0x004cdb0f */ /* 0x00550efe */;   // 0x007f9490
                else
                    build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)(((EQ_Item*)(g_pCharInfo->Inventory[msg->slot]))
                            ->ValueSSell(g_pEQMain->PriceRate, itemQuantity)), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), g_pCharInfo->Inventory[msg->slot]->Name, 0, 0, 0, 0, 0, 0) /* ValueSSell 0x004cdb0f */ /* 0x00537d39 */;
            }
            g_pCharInfo->ItemSold(   // 0x004bfdbd
                ((EQ_Item*)(g_pCharInfo->Inventory[msg->slot]))
                    ->ValueSell(g_pEQMain->PriceRate, itemQuantity));   // ValueSell 0x004cdac6
            g_pEqSoundManager->WavePlay(0x8a, 0); // 0x004d518b
            g_pEverQuest->dsp_chat((char*)((int)messageBuffer), 0x114, 1); // 0x00537f99
            item = (int)g_pCharInfo->Inventory[msg->slot];
            if (((EQ_Item*)item)->Type == 1) {
              containerCount = 0;
              if (((EQ_Container*)item)->Capacity > 0) {
                p = &((EQ_Container*)item)->items[0];
                do {
                    if (*p != 0) {
                        if (IsStackable((EQ_Item*)(*p)) != 0) {   // 0x004f0bd4
                            itemQuantity = ((int)(unsigned char)((EQ_Equipment*)*p)->StackCount - 1) / (int)(char)((EQ_Equipment*)*p)->MaxCharges + 1;
                            if (g_pMerchant == 0)
                                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)(((EQ_Item*)(*p))->ValueSSell(g_pEQMain->PriceRate, itemQuantity)), (char*)(g_pStringTable->getString(STR_THE_MERCHANT, 0)), g_pCharInfo->Inventory[msg->slot]->Name, 0, 0, 0, 0, 0, 0) /* ValueSSell 0x004cdb0f */ /* 0x00550efe */;   // 0x007f9490
                            else
                                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)(((EQ_Item*)(*p))->ValueSSell(g_pEQMain->PriceRate, itemQuantity)), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), g_pCharInfo->Inventory[msg->slot]->Name, 0, 0, 0, 0, 0, 0) /* ValueSSell 0x004cdb0f */ /* 0x00537d39 */;
                        } else {
                            itemQuantity = 1;
                            if (g_pMerchant == 0)
                                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)(((EQ_Item*)(*p))->ValueSSell(g_pEQMain->PriceRate, itemQuantity)), (char*)(g_pStringTable->getString(STR_THE_MERCHANT, 0)), g_pCharInfo->Inventory[msg->slot]->Name, 0, 0, 0, 0, 0, 0) /* ValueSSell 0x004cdb0f */ /* 0x00550efe */;   // 0x007f9490
                            else
                                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)(((EQ_Item*)(*p))->ValueSSell(g_pEQMain->PriceRate, itemQuantity)), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), g_pCharInfo->Inventory[msg->slot]->Name, 0, 0, 0, 0, 0, 0) /* ValueSSell 0x004cdb0f */ /* 0x00537d39 */;
                        }
                        g_pCharInfo->ItemSold(   // 0x004bfdbd
                            ((EQ_Item*)(*p))->ValueSell(g_pEQMain->PriceRate, itemQuantity));   // ValueSell 0x004cdac6
                        g_pEverQuest->dsp_chat((char*)((int)messageBuffer), 0x114, 1); // 0x00537f99
                    }
                    containerCount++;
                    p++;
                } while (containerCount < (int)((EQ_Container*)item)->Capacity);
              }
            }
            ::operator delete((void *)(g_pCharInfo->Inventory[msg->slot]));  // 0x005c63b3
            g_pCharInfo->Inventory[msg->slot] = 0;
            (g_pDisplay->*(void (CDisplay::*)(EQPlayer*, unsigned char, int))(void (CDisplay::*)(EQPlayer*, int, int))&CDisplay::UpdateItemSlot)(   // 0x004a9e55 (re-typed: the caller's unsigned char argument kept)
                g_pSelf, (unsigned char)GetTextureSlot(msg->slot), (int)g_0x005fba28);   // 0x004f0c1f
            UpdateLight(g_pCharInfo);
            goto epilogue;
        }
        g_pEverQuest->dsp_chat((char*)((int)"Error.  Tried to sell possessions that were NULL."), 0xd, 1); // 0x00537f99; 0x005fd5c0
        goto epilogue;
    }
    else {
        BagSub bs;
        bs.bag = (slotIndex - 0x1e) / 10;
        bs.sub = (slotIndex - 0x1e) % 10;
        item = (int)g_pCharInfo->Inventory[(short)bs.bag];
        if (item != 0 && ((EQ_Item*)item)->Type == 1) {
            item = (int)&((EQ_Container*)item)->items[(short)bs.sub];   // from here item holds the bag slot (EQ_Item**)
            if (*(EQ_Item**)item != 0) {
                if (IsStackable((EQ_Item*)(*(EQ_Item**)item)) != 0) {   // 0x004f0bd4
                    itemQuantity = ((int)((EQ_Equipment*)*(EQ_Item**)item)->StackCount - 1) / (int)((EQ_Equipment*)*(EQ_Item**)item)->MaxCharges + 1;
                    if (g_pMerchant == 0)
                        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)(((EQ_Item*)(*(EQ_Item**)item))->ValueSSell(g_pEQMain->PriceRate, itemQuantity)), (char*)(g_pStringTable->getString(STR_THE_MERCHANT, 0)), (*(EQ_Item**)item)->Name, 0, 0, 0, 0, 0, 0) /* ValueSSell 0x004cdb0f */ /* 0x00550efe */;   // 0x007f9490
                    else
                        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)(((EQ_Item*)(*(EQ_Item**)item))->ValueSSell(g_pEQMain->PriceRate, itemQuantity)), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (*(EQ_Item**)item)->Name, 0, 0, 0, 0, 0, 0) /* ValueSSell 0x004cdb0f */ /* 0x00537d39 */;
                } else {
                    itemQuantity = 1;
                    if (g_pMerchant == 0)
                        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)(((EQ_Item*)(*(EQ_Item**)item))->ValueSSell(g_pEQMain->PriceRate, itemQuantity)), (char*)(g_pStringTable->getString(STR_THE_MERCHANT, 0)), (*(EQ_Item**)item)->Name, 0, 0, 0, 0, 0, 0) /* ValueSSell 0x004cdb0f */ /* 0x00550efe */;   // 0x007f9490
                    else
                        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)(((EQ_Item*)(*(EQ_Item**)item))->ValueSSell(g_pEQMain->PriceRate, itemQuantity)), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (*(EQ_Item**)item)->Name, 0, 0, 0, 0, 0, 0) /* ValueSSell 0x004cdb0f */ /* 0x00537d39 */;
                }
                g_pCharInfo->ItemSold(   // 0x004bfdbd
                    ((EQ_Item*)(*(EQ_Item**)item))->ValueSell(g_pEQMain->PriceRate, itemQuantity));   // ValueSell 0x004cdac6
                g_pEqSoundManager->WavePlay(0x8a, 0); // 0x004d518b
                g_pEverQuest->dsp_chat((char*)((int)messageBuffer), 0x114, 1); // 0x00537f99
                ::operator delete((void *)(*(EQ_Item**)item));  // 0x005c63b3
                *(EQ_Item**)item = 0;
                goto epilogue;
            }
            g_pEverQuest->dsp_chat((char*)((int)"Error.  Tried to sell possessions that were NULL."), 0xd, 1); // 0x00537f99; 0x005fd5c0
            goto epilogue;
        }
        g_pEverQuest->dsp_chat((char*)((int)"Error.  Tried to sell possessions in container that were NULL."), 0xd, 1); // 0x00537f99; 0x005fd580
        goto epilogue;
    }


epilogue:
    g_pEQMain->MerchantReady = 1;
    if (g_WaitingForServerAck > 0)
        g_WaitingForServerAck = g_WaitingForServerAck - 1;
    else
        g_WaitingForServerAck = 0;
    g_0x00798730 = g_0x00798730 + 1;
    if (g_0x00798730 > 9)
        g_0x00798730 = 0;
    g_0x00798708[g_0x00798730] = 0xc;
    g_0x007986e0[g_0x00798730] = time(0);  // 0x005c664d
    UpdateLight(g_pCharInfo);
    if (g_pCharInfo->Inventory[0] != 0)
        g_pDisplay->CursorHasItem = 1;
    else
        g_pDisplay->CursorHasItem = 0;
    g_pEQMain->NeedsRedraw = 1;
}
#pragma optimize("", on)
