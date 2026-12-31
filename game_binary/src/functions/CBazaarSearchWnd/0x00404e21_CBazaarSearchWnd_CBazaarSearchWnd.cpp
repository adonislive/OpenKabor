#include "CBazaarSearchWnd.h"
#include "CEditWnd.h"
#include "CListWnd.h"
#include "CEditBaseWnd.h"
#include "CComboWnd.h"
// 0x00404e21 CBazaarSearchWnd::CBazaarSearchWnd (1698B, monster ctor)
// __thiscall(this, CXWnd* parent) -> this, RET 4, this=ESI
// SEH __EH_prolog cookie 0x5d8450
// Twin: CRaidOptionsWnd::CRaidOptionsWnd 0x0042f6db, CBazaarWnd::CBazaarWnd 0x004068b8

// CXStr name literals (GetChildItem)
// combo InsertChoice literals

#include "CXStr.h"

#include "CSidlScreenWnd.h"





#include "StringTable.h"
#include "CControlTemplate.h"
extern const short g_0x005e3844[];   // 0x005e3844
extern const short g_0x005e390c[];   // 0x005e390c
extern const short g_0x005e3980[];   // 0x005e3980
extern const short g_0x005e39d4[];   // 0x005e39d4
extern const short g_0x005e3a30[];   // 0x005e3a30



// 0x00404e21 CBazaarSearchWnd::CBazaarSearchWnd
CBazaarSearchWnd::CBazaarSearchWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("BazaarSearchWnd"))   // 0x005fb988
{
    Activated = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        ItemList = (CListWnd*)GetChildItem(CXStr("BZR_ItemList"));   // 0x005fb978
        QueryButton = (CButtonWnd*)GetChildItem(CXStr("BZR_QueryButton"));   // 0x005fb968
        WelcomeButton = (CButtonWnd*)GetChildItem(CXStr("BZR_WelcomeButton"));   // 0x005fb954
        UpdatePlayerButton = (CButtonWnd*)GetChildItem(CXStr("BZR_UpdatePlayerButton"));   // 0x005fb93c
        RequestItemButton = (CButtonWnd*)GetChildItem(CXStr("BZR_RequestItemButton"));   // 0x005fb924
        Default = (CButtonWnd*)GetChildItem(CXStr("BZR_Default"));   // 0x005fb918
        ItemNameLabel = (CLabel*)GetChildItem(CXStr("BZR_ItemNameLabel"));   // 0x005fb904
        PlayersLabel = (CLabel*)GetChildItem(CXStr("BZR_PlayersLabel"));   // 0x005fb8f0
        ItemSlotLabel = (CLabel*)GetChildItem(CXStr("BZR_ItemSlotLabel"));   // 0x005fb8dc
        StatSlotLabel = (CLabel*)GetChildItem(CXStr("BZR_StatSlotLabel"));   // 0x005fb8c8
        RaceSlotLabel = (CLabel*)GetChildItem(CXStr("BZR_RaceSlotLabel"));   // 0x005fb8b4
        ClassSlotLabel = (CLabel*)GetChildItem(CXStr("BZR_ClassSlotLabel"));   // 0x005fb8a0
        ItemTypeLabel = (CLabel*)GetChildItem(CXStr("BZR_ItemTypeLabel"));   // 0x005fb88c
        SearchResultLabel = (CLabel*)GetChildItem(CXStr("BZR_SearchResultLabel"));   // 0x005fb874
        MaxPriceLabel = (CLabel*)GetChildItem(CXStr("BZR_MaxPriceLabel"));   // 0x005fb860
        MinPriceLabel = (CLabel*)GetChildItem(CXStr("BZR_MinPriceLabel"));   // 0x005fb84c
        ItemSlotCombobox = (CComboWnd*)GetChildItem(CXStr("BZR_ItemSlotCombobox"));   // 0x005fb834
        StatSlotCombobox = (CComboWnd*)GetChildItem(CXStr("BZR_StatSlotCombobox"));   // 0x005fb81c
        RaceSlotCombobox = (CComboWnd*)GetChildItem(CXStr("BZR_RaceSlotCombobox"));   // 0x005fb804
        ClassSlotCombobox = (CComboWnd*)GetChildItem(CXStr("BZR_ClassSlotCombobox"));   // 0x005fb7ec
        ItemTypeCombobox = (CComboWnd*)GetChildItem(CXStr("BZR_ItemTypeCombobox"));   // 0x005fb7d4
        PlayersCombobox = (CComboWnd*)GetChildItem(CXStr("BZR_PlayersCombobox"));   // 0x005fb7c0
        ItemNameInput = (CEditWnd*)GetChildItem(CXStr("BZR_ItemNameInput"));   // 0x005fb7ac
        MaxPriceInput = (CEditWnd*)GetChildItem(CXStr("BZR_MaxPriceInput"));   // 0x005fb798
        MinPriceInput = (CEditWnd*)GetChildItem(CXStr("BZR_MinPriceInput"));   // 0x005fb784

        if ((int)ItemNameInput)
            ((CEditBaseWnd*)(((CEditBaseWnd*)(int)ItemNameInput)))->SetMaxChars(0x1e); // 0x0040401c
        if ((int)MaxPriceInput) {
            MaxPriceInput->FilterMode = 3;
            ((CEditBaseWnd*)(((CEditBaseWnd*)(int)MaxPriceInput)))->SetMaxChars(7); // 0x0040401c
        }
        if ((int)MinPriceInput) {
            MinPriceInput->FilterMode = 3;
            ((CEditBaseWnd*)(((CEditBaseWnd*)(int)MinPriceInput)))->SetMaxChars(7); // 0x0040401c
        }

        if ((int)PlayersCombobox) {
            ((CComboWnd*)(((CComboWnd*)(int)PlayersCombobox)))->SetColors(-1, 0xffffff00, 0xff808080);
            ((CComboWnd*)(((CComboWnd*)(int)PlayersCombobox)))->InsertChoice(CXStr("All Traders"));   // 0x005fb778
            ((CComboWnd*)(((CComboWnd*)(int)PlayersCombobox)))->SetChoice(0);
        }
        if ((int)ItemTypeCombobox) {
            ((CComboWnd*)(((CComboWnd*)(int)ItemTypeCombobox)))->SetColors(-1, 0xffffff00, 0xff808080);
            ((CComboWnd*)(((CComboWnd*)(int)ItemTypeCombobox)))->InsertChoice(CXStr("Any Type"));   // 0x005fb76c
            for (int p = (int)g_0x005e3844; p < (int)(g_0x005e3844 + 99); p += 6)   // 0x005e3844; 0x005e390a
                ((CComboWnd*)(((CComboWnd*)(int)ItemTypeCombobox)))->InsertChoice(CXStr((const char*)(int)g_pStringTable->getString(*(short*)p, 0))); // 0x007f9490; 0x00550efe
            ((CComboWnd*)(((CComboWnd*)(int)ItemTypeCombobox)))->SetChoice(0);
        }
        if ((int)ClassSlotCombobox) {
            ((CComboWnd*)(((CComboWnd*)(int)ClassSlotCombobox)))->SetColors(-1, 0xffffff00, 0xff808080);
            ((CComboWnd*)(((CComboWnd*)(int)ClassSlotCombobox)))->InsertChoice(CXStr("Any Class"));   // 0x005fb760
            for (int p = (int)g_0x005e39d4; p < (int)(g_0x005e39d4 + 45); p += 6)   // 0x005e39d4; 0x005e3a2e
                ((CComboWnd*)(((CComboWnd*)(int)ClassSlotCombobox)))->InsertChoice(CXStr((const char*)(int)g_pStringTable->getString(*(short*)p, 0))); // 0x007f9490; 0x00550efe
            ((CComboWnd*)(((CComboWnd*)(int)ClassSlotCombobox)))->SetChoice(0);
        }
        if ((int)RaceSlotCombobox) {
            ((CComboWnd*)(((CComboWnd*)(int)RaceSlotCombobox)))->SetColors(-1, 0xffffff00, 0xff808080);
            ((CComboWnd*)(((CComboWnd*)(int)RaceSlotCombobox)))->InsertChoice(CXStr("Any Race"));   // 0x005fb754
            for (int p = (int)g_0x005e3980; p < (int)(g_0x005e3980 + 42); p += 6)   // 0x005e3980; 0x005e39d4
                ((CComboWnd*)(((CComboWnd*)(int)RaceSlotCombobox)))->InsertChoice(CXStr((const char*)(int)g_pStringTable->getString(*(short*)p, 0))); // 0x007f9490; 0x00550efe
            ((CComboWnd*)(((CComboWnd*)(int)RaceSlotCombobox)))->SetChoice(0);
        }
        if ((int)StatSlotCombobox) {
            ((CComboWnd*)(((CComboWnd*)(int)StatSlotCombobox)))->SetColors(-1, 0xffffff00, 0xff808080);
            ((CComboWnd*)(((CComboWnd*)(int)StatSlotCombobox)))->InsertChoice(CXStr("Any Stat"));   // 0x005fb748
            for (int p = (int)g_0x005e3a30; p < (int)(g_0x005e3a30 + 45); p += 6)   // 0x005e3a30; 0x005e3a8a
                ((CComboWnd*)(((CComboWnd*)(int)StatSlotCombobox)))->InsertChoice(CXStr((const char*)(int)g_pStringTable->getString(*(short*)p, 0))); // 0x007f9490; 0x00550efe
            ((CComboWnd*)(((CComboWnd*)(int)StatSlotCombobox)))->SetChoice(0);
        }
        if ((int)ItemSlotCombobox) {
            ((CComboWnd*)(((CComboWnd*)(int)ItemSlotCombobox)))->SetColors(-1, 0xffffff00, 0xff808080);
            ((CComboWnd*)(((CComboWnd*)(int)ItemSlotCombobox)))->InsertChoice(CXStr("Any Slot"));   // 0x005fb73c
            for (int p = (int)g_0x005e390c; p < (int)(g_0x005e390c + 57); p += 6)   // 0x005e390c; 0x005e397e
                ((CComboWnd*)(((CComboWnd*)(int)ItemSlotCombobox)))->InsertChoice(CXStr((const char*)(int)g_pStringTable->getString(*(short*)p, 0))); // 0x007f9490; 0x00550efe
            ((CComboWnd*)(((CComboWnd*)(int)ItemSlotCombobox)))->SetChoice(0);
        }

        ((CListWnd*)(((CListWnd*)(int)ItemList)))->SetColors(-1, 0xffffff00, 0xff808080); // 0x0057c7b0
        ((CListWnd*)(((CListWnd*)(int)ItemList)))->SetColumnJustification(0, 0); // 0x005792d0
        ((CListWnd*)(((CListWnd*)(int)ItemList)))->SetColumnJustification(1, 1); // 0x005792d0
        ((CListWnd*)(((CListWnd*)(int)ItemList)))->SetColumnJustification(2, 0); // 0x005792d0
        ((CListWnd*)(((CListWnd*)(int)ItemList)))->SetColumnJustification(3, 0); // 0x005792d0
        ItemList->HeaderTextColor = 0xff8aa3ff;
        ItemList->ColumnsSizable = 1;
    }
}
