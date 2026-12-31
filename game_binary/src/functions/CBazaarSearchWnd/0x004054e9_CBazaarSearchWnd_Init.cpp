#include "EQ_PC.h"
#include "CBazaarSearchWnd.h"
#include "CListWnd.h"
#include "CEditWnd.h"

// 0x004054e9 CBazaarSearchWnd_Init
// Pattern: CXStr temp on stack passed to virtual SetWindowText

#include "CXStr.h"
extern "C" char g_0x005fba28[];   // 0x005fba28
extern "C" char string_ToBeginSearchingForItemsSelectASearchPar[];   // 0x005fb998



void __cdecl text_to_client(EQ_Character* entity, char* msg, int color);   // definer's C++ declaration; 0x004ef3e1


#pragma optimize("y", off)
void CBazaarSearchWnd::Init()   // 0x004054e9
{
    InitListArray(); // 0x004054c3
    UpdatePlayerCombo(); // 0x0040557d
    ItemList->DeleteAll();   // CListWnd vtable slot 69
    if (MaxPriceInput)
        MaxPriceInput->SetWindowTextA(CXStr(g_0x005fba28));   // 0x005fba28
    if (MinPriceInput)
        MinPriceInput->SetWindowTextA(CXStr(g_0x005fba28));   // 0x005fba28
    text_to_client(g_pCharInfo, string_ToBeginSearchingForItemsSelectASearchPar, 0xf);   // 0x004ef3e1; 0x005fb998
}
#pragma optimize("y", on)
