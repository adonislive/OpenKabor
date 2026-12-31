#include "CBazaarWnd.h"
#include "EQ_Item.h"
#include <stdio.h>  // sprintf (the real C runtime header)
// 0x004077f9 CBazaarWnd_StoreSelectedPrice -- single-function isolation of src/CBazaarWnd_v.cpp
// It returns bool, as MMOBUGS's list has it (EQClasses.h:812); ours returned char. Callers: WndNotification 0x00407e47.
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);


#pragma optimize("y", off)
bool CBazaarWnd::StoreSelectedPrice()   // 0x004077f9
{
    char msgBuf[256];
    char found = 0;
    EQ_Item* selectedItem = SelectedItem;
    int price = GetPrice(); // 0x00407caf
    int slot = 0;
    int count = 80;
    do {
        int targetId = (int)selectedItem->ID;
        if (Entries[slot].ItemId == targetId) {
            Entries[slot].Price = price;
            found = 1;
        }
        slot++;
        count--;
    } while (count != 0);
    if (found) {
        char* priceStr = GetPriceString(price); // 0x00406e6e
        sprintf(msgBuf, "Item: %s price set to (%s), INI file updated.", SelectedItem->Name, priceStr);  // 0x005c5f6c; 0x005fbf00
        AddBazaarText((char*)((int)msgBuf), 0xa); // 0x00406cbd
        sprintf(msgBuf, (char*)"%d", price);  // 0x005c5f6c; 0x005fb348
        char* iniPath = (char*)&IniPath;
        WritePrivateProfileStringA(
            "ItemToSell",   // 0x005fbec8
            selectedItem->Name,
            msgBuf,
            iniPath);
        return 1;
    }
    return 0;
}
#pragma optimize("y", on)
