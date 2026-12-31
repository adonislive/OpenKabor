#include "EQ_Item.h"
// 0x004ef891 ClearOutRentables  __cdecl
#include "EQ_Container.h"
#include "EQ_PC.h"

int __cdecl ClearOutRentables(EQ_PC* charInfo, int deleteItems)   // 0x004ef891
{
    int result;
    if (charInfo == 0) {
        result = 0;
    }
    else {
        short* slotIdPtr = charInfo->InventoryItemId;
        int i = 0;
        do {
            int slotOffset = 0xa1 + i * 10;
            EQ_Item** iter = &charInfo->Inventory[i];
            if (*iter != 0) {
                EQ_Item* itemData = *iter;
                if (itemData->Type == 1) {
                    int containerItemIndex = 0;
                    if (containerItemIndex < (int)((EQ_Container*)itemData)->Capacity) {
                        short* containerSlotPtr = &charInfo->BagItemId[80];
                        EQ_Item** containerItemPtr = ((EQ_Container*)itemData)->items;
                        do {
                            EQ_Item* subItemData = *containerItemPtr;
                            if (subItemData != 0 && subItemData->NoRent == 0) {
                                if (deleteItems != 0) {
                                    ::operator delete(subItemData);  // 0x005c63b3
                                    *containerItemPtr = 0;
                                }
                                if (slotOffset >= 0x17d) {
                                    ((short*)charInfo)[slotOffset + containerItemIndex + ((int)&containerItemIndex - (int)&containerItemIndex)] |= 0xffff;
                                } else {
                                    *containerSlotPtr |= 0xffff;
                                }
                            }
                            containerItemIndex++;
                            containerSlotPtr++;
                            containerItemPtr++;
                        } while (containerItemIndex < (int)((EQ_Container*)itemData)->Capacity);
                    }
                    if (itemData->NoRent == 0) {
                        if (deleteItems != 0) {
                            EQ_Container* cont = (EQ_Container*)itemData;
                            if (cont != 0) {
                                cont->~EQ_Container();   // ~EQ_Container 0x004cd789
                                ::operator delete(cont);  // 0x005c63b3
                            }
                            *iter = 0;
                        }
                        short* slotPtr = &charInfo->BagItemId[80];
                        *slotIdPtr |= 0xffff;
                        int so = slotOffset;
                        int itemIndex = 0;
                        do {
                            if (so >= 0x17d) {
                                ((short*)charInfo)[so + itemIndex] |= 0xffff;
                            } else {
                                *slotPtr |= 0xffff;
                            }
                            itemIndex++;
                            slotPtr++;
                            so = slotOffset;
                        } while (itemIndex < 10);
                    }
                }
                else if (itemData->NoRent == 0) {
                    if (deleteItems != 0) {
                        ::operator delete(itemData);  // 0x005c63b3
                        *iter = 0;
                    }
                    *slotIdPtr |= 0xffff;
                }
            }
            i++;
            slotIdPtr++;
        } while (i < 30);
        result = 1;
    }
    return result;
}
