// CBazaarSearchWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00404e21 calls the CSidlScreenWnd ctor); `new 0x39f0`; vtable 0x005e3a8c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CBAZAARSEARCHWND_H
#define CBAZAARSEARCHWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CComboWnd;
class CEditWnd;
class CLabel;
class CListWnd;
struct BazaarSearchResponsePacket;   // HandleBazaarMsg's parameter (Packets.h)
struct BazaarItemRecord {   // one row of CBazaarSearchWnd::Records, 0x90 bytes: AddItemtoList fills it; SortItemList copies the rows and adds them again
    char PlayerName[0x40];  // +0x00  AddItemtoList's desc (our local descBuf): HandleBazaarMsg passes the Name of the g_EntityArray player its message names; list column 2
    char ItemName[0x40];    // +0x40  AddItemtoList's name (our local nameBuf); list column 0
    int  Price;             // +0x80  list column 1 (GetPriceString)
    int  Index;             // +0x84  the list row; InitListArray 0x004054c3 sets -1
    int  ItemID;            // +0x88  the item id: HandleBazaarMsg passes its message's BSSItemID (BazaarSearchResponsePacket, 0x4211); WndNotification sends its low word as ItemViewRequest_Struct::item_id (0x4264)
    int  Quantity;          // +0x8C  list column 3 when not 0
};
class CBazaarSearchWnd : public CSidlScreenWnd {   // vtable 0x005e3a8c
public:
    CBazaarSearchWnd(int* parent);
    void InitListArray();                                                     // 0x004054c3 (MMOBUGS's list's name; ours: ClearBazaarSearchItems. Resets all 100 Records: Index -1, the rest zero)
    void Init();                                                              // 0x004054e9
    void UpdatePlayerUpdateButton(char);                                      // 0x0040556d
    void UpdatePlayerCombo();                                                 // 0x0040557d
    void Activate();                                                          // 0x00405686 (Mac's, PPC's and MMOBUGS's list's name; ours: InitializeBazaarSearchWindow. In zone 0x97: Init 0x004054e9, CXWnd::Show 0x00572310, Activated = 1, sort reset, CSidlScreenWnd::LoadIniListWnd 0x00570440; then UpdateComboButtons 0x00405e27)
    char* GetPriceString(unsigned int);                                       // 0x0040570e
    void SortItemList(int);                                                   // 0x0040581e
    void AddItemtoList(char*, int, char*, int, int);                          // 0x00405c30
    void UpdateComboButtons();                                                // 0x00405e27 (Mac's, PPC's and MMOBUGS's list's name; ours: UpdateBazaarSearchUIState. Enables the comboboxes and name input, then the query / request buttons from the choices)
    void HandleBazaarMsg(BazaarSearchResponsePacket*);                        // 0x004060b5 (message 0x4211)
    void doQuery();                                                           // 0x0040614c (Zeal's name, game_ui.h:1318; ours: PerformBazaarSearch. Builds and sends the bazaar search request, message 0x4211 command 7)
    virtual void Deactivate();                                                // 0x004056e7 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0040642a (override of CSidlScreenWnd::WndNotification)
    virtual int OnProcessFrame();                                             // 0x004076f8 (override of CXWnd::OnProcessFrame, vtable +0xac; eqgame folds it with CBazaarWnd::OnProcessFrame 0x004076f8 -- defined in that class's file)
    virtual int Draw();                                                       // 0x00413b14 (override of CXWnd::Draw, vtable +0x0c; eqgame folds it with the return-0 function there -- defined in that file)

    unsigned char Activated;           // +0x134  Zeal: Set to 1 when activated and 0 in Deactivate().
    char          Unknown135[0x3];     // +0x135  no access found
    int           SortAscending[4];    // +0x138  WndNotification toggles one per column; SortItemList reads it
    int           SortColumn;          // +0x148  SortItemList parameter
    BazaarItemRecord Records[100];     // +0x14C  the search results; InitListArray 0x004054c3 loops 100; ends exactly at ItemList
    CListWnd*     ItemList;            // +0x398C  GetChildItem("BZR_ItemList"), xml Listbox
    CButtonWnd*   QueryButton;         // +0x3990  GetChildItem("BZR_QueryButton"), xml Button
    CButtonWnd*   WelcomeButton;       // +0x3994  GetChildItem("BZR_WelcomeButton"), xml Button
    CButtonWnd*   UpdatePlayerButton;  // +0x3998  GetChildItem("BZR_UpdatePlayerButton"), xml Button
    CButtonWnd*   RequestItemButton;   // +0x399C  GetChildItem("BZR_RequestItemButton"), xml Button
    CButtonWnd*   Default;             // +0x39A0  GetChildItem("BZR_Default"), xml Button
    CLabel*       ItemNameLabel;       // +0x39A4  GetChildItem("BZR_ItemNameLabel"), xml Label
    CLabel*       PlayersLabel;        // +0x39A8  GetChildItem("BZR_PlayersLabel"), xml Label
    CLabel*       ItemSlotLabel;       // +0x39AC  GetChildItem("BZR_ItemSlotLabel"), xml Label
    CLabel*       StatSlotLabel;       // +0x39B0  GetChildItem("BZR_StatSlotLabel"), xml Label
    CLabel*       RaceSlotLabel;       // +0x39B4  GetChildItem("BZR_RaceSlotLabel"), xml Label
    CLabel*       ClassSlotLabel;      // +0x39B8  GetChildItem("BZR_ClassSlotLabel"), xml Label
    CLabel*       ItemTypeLabel;       // +0x39BC  GetChildItem("BZR_ItemTypeLabel"), xml Label
    CLabel*       SearchResultLabel;   // +0x39C0  GetChildItem("BZR_SearchResultLabel"), xml Label
    CLabel*       MaxPriceLabel;       // +0x39C4  GetChildItem("BZR_MaxPriceLabel"), xml Label
    CLabel*       MinPriceLabel;       // +0x39C8  GetChildItem("BZR_MinPriceLabel"), xml Label
    CComboWnd*    ItemSlotCombobox;    // +0x39CC  GetChildItem("BZR_ItemSlotCombobox"), xml Combobox
    CComboWnd*    StatSlotCombobox;    // +0x39D0  GetChildItem("BZR_StatSlotCombobox"), xml Combobox
    CComboWnd*    RaceSlotCombobox;    // +0x39D4  GetChildItem("BZR_RaceSlotCombobox"), xml Combobox
    CComboWnd*    ClassSlotCombobox;   // +0x39D8  GetChildItem("BZR_ClassSlotCombobox"), xml Combobox
    CComboWnd*    ItemTypeCombobox;    // +0x39DC  GetChildItem("BZR_ItemTypeCombobox"), xml Combobox
    CComboWnd*    PlayersCombobox;     // +0x39E0  GetChildItem("BZR_PlayersCombobox"), xml Combobox
    CEditWnd*     ItemNameInput;       // +0x39E4  GetChildItem("BZR_ItemNameInput"), xml Editbox
    CEditWnd*     MaxPriceInput;       // +0x39E8  GetChildItem("BZR_MaxPriceInput"), xml Editbox
    CEditWnd*     MinPriceInput;       // +0x39EC  GetChildItem("BZR_MinPriceInput"), xml Editbox

};                                                                // 0x39F0 bytes

#define g_pBazaarSearchWnd     g_0x0063d674   // 0x0063d674  new CBazaarSearchWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CBazaarSearchWnd* g_0x0063d674;   // g_pBazaarSearchWnd

#endif // CBAZAARSEARCHWND_H
