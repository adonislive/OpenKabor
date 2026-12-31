#include "EQ_Bag.h"
#include "StringTable.h"   // the constants this file now names
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x00471660 EQ_Main_Btn_Merc_Buy_Sell
// member fn of EQ_Main (ECX=this=ESI), void return

#include "EQ_Item.h"

#include "CEverQuest.h"
#include "EQ_Main.h"

#include "EQ_Overlay.h"





#include "EQMisc.h"


#include "CDisplay.h"
#include "EQ_HSlider2.h"
void EQ_Main::Btn_Merc_Buy_Sell()   // 0x00471660
{
    int zero = 0;
    char buffer[0x200];

    if (MerchantOpen == zero)
        return;

    if (MerchantReady == zero) {
        if (g_pMerchant == 0)
            return;
        build_token_string_PARAM((char*)(buffer), (int)(STR_TELLS_YOU_HOLD_YOUR_HORSES_THERE), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
        g_pEverQuest->dsp_chat(buffer, 0x111, 1); // 0x00537f99
        return;
    }

    if (SelectedItem == 0)
        return;
    EQ_Item* selectedItem = (EQ_Item*)(*SelectedItem);
    if (selectedItem == 0)
        return;

    if (SelectedItemIndex < 0x1e) {
        short canBuyItem = zero;
        if (HasLoreItem(g_pCharInfo, selectedItem->ID, selectedItem) != 0) {   // 0x004f1469
            build_token_string_PARAM((char*)(buffer), (int)(STR_DUPE_LORE_MERCHANT), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
            g_pEverQuest->dsp_chat(buffer, 0x111, 1); // 0x00537f99
            return;
        }
        int invIdx = 0;
        int counter = 8;
        do {
            EQ_Container* pInv = (EQ_Container*)(g_pCharInfo->Inventory[22 + invIdx]);
            if (pInv == 0) {
                canBuyItem = 1;
            } else if (pInv->Type == 1) {
                short s = 0;
                if (pInv->Capacity > 0) {
                    do {
                        EQ_Item** slotAddr = &pInv->items[s];
                        EQ_Item* slotItem = *slotAddr;
                        if (slotItem == 0 ||
                            (IsStackable(slotItem) != 0 &&   // 0x004f0bd4
                             IsStackable((EQ_Item*)(*SelectedItem)) != 0 &&   // 0x004f0bd4
                             (*slotAddr)->ID ==
                             ((EQ_Item*)*SelectedItem)->ID)) {
                            canBuyItem = 1;
                        }
                        s = s + 1;
                    } while (s < (short)pInv->Capacity);
                }
            } else {
                if (IsStackable(pInv) != 0 &&   // 0x004f0bd4
                    IsStackable((EQ_Item*)(*SelectedItem)) != 0 &&   // 0x004f0bd4
                    g_pCharInfo->Inventory[22 + invIdx]->ID ==
                    ((EQ_Item*)*SelectedItem)->ID) {
                    canBuyItem = 1;
                }
            }
            invIdx = invIdx + 1;
            counter = counter - 1;
        } while (counter != 0);

        if (canBuyItem == zero) {
            build_token_string_PARAM((char*)(buffer), (int)(STR_TELLS_YOU_YOUR_INVENTORY_APPEARS_FULL), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
            g_pEverQuest->dsp_chat(buffer, 0x111, 1); // 0x00537f99
            return;
        }
        if (IsStackable((EQ_Item*)(*SelectedItem)) != zero) {   // 0x004f0bd4
            g_pHSlider2->Activate((EQ_Item** )((int)SelectedItem), SelectedItemIndex);
            return;
        }
        BuyItem(1); // 0x0047df45
        return;
    }

    short stackCount;
    if (IsStackable(selectedItem) != zero) {   // 0x004f0bd4
        EQ_Equipment* it1 = (EQ_Equipment*)(*SelectedItem);
        stackCount = (short)((it1->StackCount - 1) /
                             it1->MaxCharges + 1);
    } else {
        stackCount = 1;
    }
    EQ_Equipment* it = (EQ_Equipment*)(*SelectedItem);
    if (it->Type == 0 && it->Skill == 0x27) {
        build_token_string_PARAM((char*)(buffer), (int)(STR_TELLS_YOU_IM_NOT_INTERESTED_IN_BUYING_YOUR), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
        g_pEverQuest->dsp_chat(buffer, 0x111, 1); // 0x00537f99
        return;
    }
    if (it->Cost != zero &&
        ((EQ_Item*)it)->ValueSell(g_pEQMain->PriceRate, stackCount) != 0) {   // ValueSell 0x004cdac6
        if (IsStackable((EQ_Item*)(*SelectedItem)) != 0) {   // 0x004f0bd4
            g_pHSlider2->Activate((EQ_Item** )((int)SelectedItem), SelectedItemIndex - 0x64);
            return;
        }
        short slot = SelectedItemIndex;
        EQ_Item* item;
        if (slot < 100)
            return;
        EQ_Bag* bagPtr;
        item = (EQ_Item*)(*SelectedItem);
        if (item->Type == 1)
            goto bagsRegion;
        if (slot - 100 < 0x16) {
            g_pDisplay->HandleMaterial( (EQ_PC*)(// 0x004a28b0
                (char*)g_pCharInfo),
                slot - 0x64,
                (EQ_Equipment*)zero,
                (EQ_Equipment*)g_pCharInfo->Inventory[slot - 100]);
        }
        SellItem((int*)SelectedItem, SelectedItemIndex - 0x64); // 0x0047e0af
        return;
    bagsRegion:
        if (g_pBag1->IsActive() != 0 && // 0x0049cdab
            (char*)item == (char*)g_pBag1->Container) {
            EQ_Container* bag1f174 = g_pBag1->Container;
            if (bag1f174 != 0)
                bag1f174->isOpen = 0;
            g_pBag1->Deactivate();
            bagPtr = g_pBag1;
            goto storeIt;
        }
        if (g_pBag2->IsActive() != 0 && // 0x0049cdab
            (char*)item == (char*)g_pBag2->Container) {
            EQ_Container* bag1f174 = g_pBag1->Container;
            if (bag1f174 != 0)
                bag1f174->isOpen = 0;
            g_pBag2->Deactivate();
            bagPtr = g_pBag2;
            goto storeIt;
        }
        goto sellFail;
    storeIt:
        bagPtr->Container = (EQ_Container*)zero;
        SellItem((int*)SelectedItem, SelectedItemIndex - 0x64); // 0x0047e0af
        return;
    sellFail:
        SellItem((int*)SelectedItem, SelectedItemIndex - 0x64); // 0x0047e0af
        return;
    }
    build_token_string_PARAM((char*)(buffer), (int)(STR_TELLS_YOU_IM_NOT_INTERESTED_IN_BUYING_THAT_ITS), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
    g_pEverQuest->dsp_chat(buffer, 0x111, 1); // 0x00537f99
}
