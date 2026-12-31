#include "CEditWnd.h"
#include "CButtonWnd.h"
#include <string.h>  // strlen (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include "CBazaarSearchWnd.h"
#include "CComboWnd.h"

// 0x00405e27 CBazaarSearchWnd_UpdateComboButtons
// Mac's, PPC's and MMOBUGS's list's name; ours: UpdateBazaarSearchUIState. It enables the six comboboxes and the name
// input, then enables the query and request buttons from the combobox choices.
// __thiscall, this=ESI, SEH via __EH_prolog, CXStr-by-value GetText idiom
#include "CListWnd.h"
#pragma optimize("s", on)


#include "CXStr.h"




void CBazaarSearchWnd::UpdateComboButtons()   // 0x00405e27
{
    int flag = 0;
    RequestItemButton->IsEnabled = 0;
    QueryButton->IsEnabled = 0;
    ItemSlotCombobox->IsEnabled = 1;
    StatSlotCombobox->IsEnabled = 1;
    RaceSlotCombobox->IsEnabled = 1;
    PlayersCombobox->IsEnabled = 1;
    ClassSlotCombobox->IsEnabled = 1;
    ItemNameInput->IsEnabled = 1;
    ItemTypeCombobox->IsEnabled = 1;

    int searchTextLen = strlen(  // 0x005c69d0
        ItemNameInput->GetWindowTextA().operator char*()); // 0x00577e80

    if (ItemSlotCombobox->GetCurChoice() <= 0 && // 0x005a18a0
        StatSlotCombobox->GetCurChoice() <= 0 && // 0x005a18a0
        RaceSlotCombobox->GetCurChoice() <= 0 && // 0x005a18a0
        ClassSlotCombobox->GetCurChoice() <= 0 && // 0x005a18a0
        PlayersCombobox->GetCurChoice() <= 0 && // 0x005a18a0
        ItemTypeCombobox->GetCurChoice() <= 0 && // 0x005a18a0
        searchTextLen <= 1) {
        goto LAB_40606f;
    }

    flag = 1;
    if ((int)MaxPriceInput != 0 && (int)MinPriceInput != 0) {
        int len1 = strlen(  // 0x005c69d0
            MinPriceInput->GetWindowTextA().operator char*()); // 0x00577e80
        int len2 = strlen(  // 0x005c69d0
            MaxPriceInput->GetWindowTextA().operator char*()); // 0x00577e80
        int minPrice = atoi(  // 0x005c67f6
            MinPriceInput->GetWindowTextA().operator char*()); // 0x00577e80
        int maxPrice = atoi(  // 0x005c67f6
            MaxPriceInput->GetWindowTextA().operator char*()); // 0x00577e80
        if ((len1 != 0 || len2 != 0) && (minPrice != 0 || maxPrice != 0) &&
            maxPrice >= minPrice)
            flag = 1;
    }
LAB_40606f:
    if (((CListWnd*)(int)ItemList)->GetCurSel() >= 0)
        RequestItemButton->IsEnabled = 1;
    if (flag != 0) {
        if (PlayersCombobox->GetItemCount() > 1) // 0x005a1890
            QueryButton->IsEnabled = 1;
    }
}
#pragma optimize("", on)
