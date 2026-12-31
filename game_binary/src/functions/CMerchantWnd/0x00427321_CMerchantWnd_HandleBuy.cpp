#include "EQ_Container.h"
#include "StringTable.h"   // the constants this file now names
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "CQuantityWnd.h"
#include "CMerchantWnd.h"
#include "CButtonWnd.h"
#include "CLabel.h"
// 0x00427321 CMerchantWnd_HandleBuy

#include "EQMisc.h"


struct CMerchantWnd;

#include "CEverQuest.h"


#define VF virtual void
#undef VF



#pragma optimize("y", off)
void CMerchantWnd::HandleBuy(int quantity)
{
    char message[512];
    CMerchantWnd* self = this;
    int slotIndex;
    EQ_Container* container;
    char hasRoom;

    int zero = 0;  // EBX zero cache

    if (this->SelectedSlot != 0) {
        EQ_Container* merchantItem = (EQ_Container*)*this->SelectedSlot;
        container = merchantItem;
        if (merchantItem != 0 && g_pMerchant != 0) {
            if (HasLoreItem(g_pCharInfo, (unsigned short)merchantItem->ID, (EQ_Item*)merchantItem) != 0) {   // 0x004f1469
                // Lore conflict — stringId = 0x625
                build_token_string_PARAM((char*)(message), (int)(STR_DUPE_LORE_MERCHANT), (char*)((int)(g_pEverQuest->trimName(g_pMerchant->Name))), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
                g_pEverQuest->dsp_chat(message, 0x111, 1); // 0x00537f99
            } else {
                hasRoom = 0;
                int i_idx = 0;
                do {
                    EQ_Container* itemPtr = (EQ_Container*)g_pCharInfo->Inventory[22 + i_idx];
                    if (itemPtr == 0) {
                        hasRoom = 1;
                    } else if (itemPtr->Type == 1) {
                        slotIndex = 0;
                        if (itemPtr->Capacity > 0) {
                            EQ_Item** p = itemPtr->items;
                            do {
                                if (*p == 0) {
                                    hasRoom = 1;
                                } else if (IsStackable(*p) != 0 &&   // 0x004f0bd4
                                           IsStackable((EQ_Item*)(int)merchantItem) != 0 &&   // 0x004f0bd4
                                           (*p)->ID == merchantItem->ID) {
                                    hasRoom = 1;
                                }
                                slotIndex++;
                                p++;
                            } while (slotIndex < (int)(unsigned int)itemPtr->Capacity);
                        }
                    } else {
                        if (IsStackable((EQ_Item*)(int)itemPtr) != 0 &&   // 0x004f0bd4
                            IsStackable((EQ_Item*)(int)merchantItem) != 0 &&   // 0x004f0bd4
                            (unsigned short)((EQ_Container*)g_pCharInfo->Inventory[22 + i_idx])->ID == (unsigned short)merchantItem->ID) {
                            hasRoom = 1;
                        }
                    }
                    i_idx++;
                } while (i_idx <= 7);

                if (hasRoom == 0) {
                    // No match — stringId = 0x623
                    build_token_string_PARAM((char*)(message), (int)(STR_TELLS_YOU_YOUR_INVENTORY_APPEARS_FULL), (char*)((int)(g_pEverQuest->trimName(g_pMerchant->Name))), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
                    g_pEverQuest->dsp_chat(message, 0x111, 1); // 0x00537f99
                } else {
                    int maxQuantity = IsStackable((EQ_Item*)(int)merchantItem) != 0 ? 0x14 : 1;   // 0x004f0bd4
                    if (quantity == -1) {
                        int x, y;
                        if (self->BuyButton == 0) {
                            x = 0;
                            y = 0;
                        } else {
                            CXRect* result = &self->BuyButton->GetClientRect();   // vtable slot 54
                            x = result->left;
                            y = result->top;
                        }
                        g_pQuantityWnd->Activate(self, maxQuantity, maxQuantity, x, y, 1);   // 0x0063d658; 0x0042f28a
                    } else {
                        self->RequestBuyItem(quantity); // 0x00427902
                    }
                }
            }
        }
    }
}
#pragma optimize("", on)
