#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
#include "CBazaarSearchWnd.h"

// 0x00405c30 CBazaarSearchWnd_AddItemtoList

#include "Interlocked.h"

extern "C" char g_0x0062ffe0;   // EmptyString


#include "CXStr.h"

#include "CListWnd.h"



void CBazaarSearchWnd::AddItemtoList(char* name, int price, char* desc, int p4, int qty)   // 0x00405c30
{
    CXStr str;

    int itemIndex = ItemList->Lines.count;
    if (itemIndex >= 100)
        return;

    ItemList->AddString(CXStr("testing"), -1, 0, 0); // 0x005797a0; 0x005fba64

    Records[itemIndex].ItemID = p4;
    Records[itemIndex].Index = itemIndex;
    Records[itemIndex].Price = price;
    Records[itemIndex].Quantity = qty;
    strcpy(Records[itemIndex].ItemName, name);  // 0x005c63c0
    strcpy(Records[itemIndex].PlayerName, desc);  // 0x005c63c0

    str = (const char*)name;
    ItemList->SetItemText(itemIndex, 0, str); // 0x00579dc0

    str = (const char*)&g_0x0062ffe0;
    str = (const char*)(GetPriceString(price)); // 0x0040570e
    ItemList->SetItemText(itemIndex, 1, str); // 0x00579dc0

    str = (const char*)&g_0x0062ffe0;
    str = (const char*)desc;
    ItemList->SetItemText(itemIndex, 2, str); // 0x00579dc0

    str = (const char*)&g_0x0062ffe0;
    if (qty != 0) {
        _itoa(qty, str.operator char*(), 10);  // 0x005d65ab
    }
    ItemList->SetItemText(itemIndex, 3, str); // 0x00579dc0
}
