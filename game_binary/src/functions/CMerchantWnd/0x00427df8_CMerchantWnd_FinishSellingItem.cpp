#include "EqSoundManager.h"
#include "Packets.h"   // sell_msg, message 0x4027
#include "CMerchantWnd.h"
#include "EQ_Container.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <time.h>  // time (the real C runtime header)
extern int g_0x00798730; // g_currentZoneTime
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
#include "EQ_Equipment.h"
#include "CInvSlotMgr.h"
// 0x00427df8 CMerchantWnd_FinishSellingItem
extern "C" int g_0x005fba28;  // g_emptyWeatherString
class CContainerMgr;
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager
extern "C" int g_0x00798708;  // g_timerArray
extern "C" int g_0x007986e0;  // globalTimerTrackingArray

#include "EQMisc.h"
int __cdecl MoveItemQty(EQ_Equipment** ppSource, EQ_Equipment** ppDest, char qty, short*, void*);   // definer's C++ declaration; 0x004f09dd
extern "C" int  __cdecl GetTextureSlot(short slot);              // 0x004f0c1f; GetTextureSlot

#include "EQ_Item.h"

#include "CDisplay.h"
#include "EQ_Character.h"


#include "CEverQuest.h"

#include "StringTable.h"


#include "CContainerMgr.h"






#define IT (g_pCharInfo->Inventory[msg->slot])
#define ITS (g_pCharInfo->Inventory[sv])   // was ((EQ_Container**)(g + 0xcf0))[sv + 0x22]: 0xcf0 + 0x22 * 4 = Inventory

#define NM (g_pMerchant == 0 ? (int)g_pStringTable->getString(STR_THE_MERCHANT, 0) /* 0x007f9490; 0x00550efe */ \
           : g_pEverQuest->trimName(g_pMerchant->Name)) // 0x00537d39

#pragma optimize("y", off)
void CMerchantWnd::FinishSellingItem(sell_msg* msg)
{
    int zero = 0;
    char message[512];
    int quantity = msg->quantity;
    short sv = msg->slot;
    int item;
    EQ_Item** itemSlot;
    int index;

    if (sv >= 0) {
      if (sv < 0x1e) {
        if (ITS != 0) {
            if (g_pMerchant == 0) {
                build_token_string_PARAM((char*)(message), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)((int)((EQ_Item*)IT)->ValueSSell(this->MerchantGreed, quantity)), (char*)((int)g_pStringTable->getString(STR_THE_MERCHANT, 0)), ITS->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* ValueSSell 0x004cdb0f */ /* 0x00550efe */;   // 0x007f9490
            } else {
                build_token_string_PARAM((char*)(message), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)((int)((EQ_Item*)IT)->ValueSSell(this->MerchantGreed, quantity)), (char*)((int)( 
                    g_pEverQuest->trimName(g_pMerchant->Name))), ITS->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* ValueSSell 0x004cdb0f */ /* 0x00537d39 */;
            }
            g_pCharInfo->ItemSold(((EQ_Item*)IT)->ValueSell(this->MerchantGreed, quantity));   // 0x004bfdbd; ValueSell 0x004cdac6
            g_pEqSoundManager->WavePlay(0x8a, 0); // 0x004d518b
            g_pEverQuest->dsp_chat(message, 0x114, 1); // 0x00537f99
            item = (int)IT;
            if (((EQ_Container*)item)->Type == 1) {
                g_pContainerMgr->CloseContainer((EQ_Container*)item, 1);   // 0x0063d6b8; 0x004169e5
                index = 0;
                if (((EQ_Container*)item)->Capacity > 0) {
                    int n;
                    itemSlot = ((EQ_Container*)item)->items;
                    do {
                        if (*itemSlot != 0) {
                            if (g_pMerchant == 0) {
                                build_token_string_PARAM((char*)(message), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)((int)(*itemSlot)->ValueSSell(this->MerchantGreed, quantity)), (char*)((int)g_pStringTable->getString(STR_THE_MERCHANT, 0)), IT->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* ValueSSell 0x004cdb0f */ /* 0x00550efe */;   // 0x007f9490
                            } else {
                                build_token_string_PARAM((char*)(message), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)((int)(*itemSlot)->ValueSSell(this->MerchantGreed, quantity)), (char*)((int)( 
                                    g_pEverQuest->trimName(g_pMerchant->Name))), IT->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* ValueSSell 0x004cdb0f */ /* 0x00537d39 */;
                            }
                            g_pCharInfo->ItemSold(   // 0x004bfdbd
                                (*itemSlot)->ValueSell(this->MerchantGreed, quantity));   // ValueSell 0x004cdac6
                            g_pEverQuest->dsp_chat(message, 0x114, 1); // 0x00537f99
                        }
                        n = (int)((EQ_Container*)item)->Capacity;
                        index++;
                        itemSlot++;
                    } while (index < n);
                }
            }
            if (IsStackable((EQ_Item*)(int)IT) != 0) {   // 0x004f0bd4
                index = 0;
                MoveItemQty((EQ_Equipment**)&IT,   // 0x004f09dd; the slot as MoveItemQty's EQ_Equipment** parameter
 (EQ_Equipment** )(&index), quantity,
                             &g_pCharInfo->InventoryItemId[msg->slot],
                             (short*)&quantity + 1);
                if (index != 0)
                    ::operator delete((void *)(index));  // 0x005c63b3
            } else {
                ::operator delete((void *)((int)IT));  // 0x005c63b3
                IT = 0;
            }
            g_pDisplay->UpdateItemSlot(g_pSelf, // 0x004a9e55
                GetTextureSlot(msg->slot), (int)&g_0x005fba28);   // 0x004f0c1f
            UpdateLight(g_pCharInfo);
        } else {
            g_pEverQuest->dsp_chat("Error.  Tried to sell possessions that were NULL.", 0xd, 1); // 0x00537f99; 0x005fd5c0
        }
    }
    else {
        int bagQuot = (sv - 0x1e) / 10;
        int bagRem = (sv - 0x1e) % 10;
        EQ_Container* bag = (EQ_Container*)g_pCharInfo->Inventory[bagQuot];
        if (bag == 0 || bag->Type != 1) {
            g_pEverQuest->dsp_chat("Error.  Tried to sell possessions in container that were NULL.", 0xd, 1); // 0x00537f99; 0x005fd580
        } else {
            EQ_Item** slot = &bag->items[bagRem];   // the bag slot being sold from
            EQ_Item* bagItem = *slot;
            if (bagItem != 0) {
                if (g_pMerchant == 0) {
                    build_token_string_PARAM((char*)(message), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)((int)(*slot)->ValueSSell(this->MerchantGreed, quantity)), (char*)((int)g_pStringTable->getString(STR_THE_MERCHANT, 0)), bagItem->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* ValueSSell 0x004cdb0f */ /* 0x00550efe */;   // 0x007f9490
                } else {
                    build_token_string_PARAM((char*)(message), (int)(STR_YOU_RECEIVE_FROM_FOR_THE_S), (char*)((int)(*slot)->ValueSSell(this->MerchantGreed, quantity)), (char*)((int)( 
                        g_pEverQuest->trimName(g_pMerchant->Name))), bagItem->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* ValueSSell 0x004cdb0f */ /* 0x00537d39 */;
                }
                g_pCharInfo->ItemSold(   // 0x004bfdbd
                    (*slot)->ValueSell(this->MerchantGreed, quantity));   // ValueSell 0x004cdac6
                g_pEqSoundManager->WavePlay(0x8a, 0); // 0x004d518b
                g_pEverQuest->dsp_chat(message, 0x114, 1); // 0x00537f99
                if (IsStackable(*slot) != 0) {   // 0x004f0bd4
                    index = 0;
                    MoveItemQty((EQ_Equipment**)slot,   // 0x004f09dd; the slot as MoveItemQty's EQ_Equipment** parameter, as above
                                 (EQ_Equipment** )(&index), quantity,
                                 &g_pCharInfo->BagItemId[(bagRem + bagQuot * 10)],
                                 (short*)&quantity + 1);
                    if (index != 0)
                        ::operator delete((void *)(index));  // 0x005c63b3
                } else {
                    ::operator delete(*slot);  // 0x005c63b3
                    *slot = 0;
                }
            } else {
                g_pEverQuest->dsp_chat("Error.  Tried to sell possessions that were NULL.", 0xd, 1); // 0x00537f99; 0x005fd5c0
            }
        }
    }
    } else {
        if (g_pMerchant == 0) {
            build_token_string_PARAM((char*)(message), (int)(STR_TELLS_YOU_IM_NOT_INTERESTED_IN_BUYING_THAT_AT), (char*)((int)g_pStringTable->getString(STR_THE_MERCHANT, 0)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00550efe */;   // 0x007f9490
        } else {
            build_token_string_PARAM((char*)(message), (int)(STR_TELLS_YOU_IM_NOT_INTERESTED_IN_BUYING_THAT_AT), (char*)((int)(g_pEverQuest->trimName(g_pMerchant->Name))), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
        }
        g_pEverQuest->dsp_chat(message, 0x113, 1); // 0x00537f99
    }

    if (g_WaitingForServerAck > zero) {
        g_WaitingForServerAck--;
    } else {
        g_WaitingForServerAck = zero;
    }
    g_0x00798730++;
    if (g_0x00798730 > 9) {
        g_0x00798730 = zero;
    }
    (&g_0x00798708)[g_0x00798730] = 0xc;
    (&g_0x007986e0)[g_0x00798730] = ((int)time((long*)(zero)));  // 0x005c664d
    UpdateLight(g_pCharInfo);
    g_pInvSlotMgr->UpdateSlots(); // 0x0063d6b4; 0x00423089
}
#pragma optimize("", on)
#undef IT
#undef NM
