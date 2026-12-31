// CBazaarWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x004068b8 calls the CSidlScreenWnd ctor); `new 0x804`; vtable 0x005e3b90.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctor / dtor definers on stand-ins,
// overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CBAZAARWND_H
#define CBAZAARWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

struct bazaarCmd;   // HandleTraderMsg's parameter (Packets.h)
class CButtonWnd;
class CInvSlotWnd;
class CStmlWnd;
class EQ_Item;
class CTextureAnimation;   // SelectBazaarSlotItem 0x004079c5's parameter (CTextureAnimation.h)
struct BazaarEntry {   // one row of CBazaarWnd::Entries, 16 bytes
    int      ItemId;        // +0x0  AddEquipmentToBazaarArray 0x004074c2 stores the item's ID; ToggleBzrItemActive 0x00407d7e and StoreSelectedPrice 0x004077f9 find the row by it
    int      Price;         // +0x4  AddEquipmentToBazaarArray 0x004074c2 (default or the ini price), StoreSelectedPrice 0x004077f9; UpdateBazaarListtoServer 0x00407cea sends the rows whose price is not 0
    EQ_Item* Item;          // +0x8  AddEquipmentToBazaarArray 0x004074c2; SelectBazaarSlotItem 0x004079c5 reads it
    char     Active;        // +0xC  UpdateBazaarListtoServer 0x00407cea sets 1 on the rows it sends; ToggleBzrItemActive 0x00407d7e sets one row; HandleTraderMsg 0x00406f95 (case 2) clears all
    char     Unknown0D[3];  // +0xD  no access found
};
class CBazaarWnd : public CSidlScreenWnd {   // vtable 0x005e3b90
public:
    CBazaarWnd(int* parent);                         // ctor 0x004068b8 (the parameter as its definer and caller have it; masked-bytes work: was CBazaarWnd(), the definer on its stand-in)
    void Init();                                                              // 0x00406aef
    void CreateBZRIniFilename();                                              // 0x00406b8f (PPC's and MMOBUGS's list's name; ours: InitializeBazaarSearchFilePath. Builds .\BZR_<name>_<server> into IniPath)
    void AddBazaarText(char*, short);                                         // 0x00406cbd
    EQ_Item* ReturnItemByIndex(int);                                          // 0x00406df5 (UNSURE: PPC's and MMOBUGS's list's name, but the body matches by item ID; ours: FindItemInBazaarBag. The item in the trader's satchels with that ID; does not use this)
    char* GetPriceString(unsigned int);                                       // 0x00406e6e
    void HandleTraderMsg(bazaarCmd*);                                         // 0x00406f95 (message 0x4212)
    void RebuildItemArray();                                                  // 0x00407293 (PPC's and MMOBUGS's list's name; ours: UpdateBazaarItemsFromInventory. Backs up the 80 Entries, rebuilds them from the inventory, restores prices)
    void BuildBazaarItemArray();                                              // 0x004073a3
    void AddEquipmentToBazaarArray(EQ_Item*, int, int);                       // 0x004074c2 (MMOBUGS's list's name, there (EQ_Item*, int, unsigned long); ours: AddItemToBazaarList(void*, int, int). Stores the item, its ID and the price in Entries[slot])
    void Activate();                                                          // 0x00407550
    void UpdateButtons();                                                     // 0x00407700 (Mac's, PPC's and MMOBUGS's list's name; ours: UpdateCoinDisplayButtons. Writes Price's platinum, gold, silver and copper into the four Money buttons)
    bool StoreSelectedPrice();                                                // 0x004077f9 (bool as MMOBUGS's list has it; ours was char)
    void UpdatePriceButtons();                                                // 0x004078ac
    void SetMoneyButton(int, int);                                            // 0x00407a6d
    int GetQtyFromCoinType(int);                                              // 0x00407acf
    void ClickedMoneyButton(int, int);                                        // 0x00407bf3
    int GetPrice();                                                           // 0x00407caf (MMOBUGS's list's name, there unsigned long; ours: GetQtyFromCoinType(), an overload with no parameter. The price in copper from the four coin types)
    int UpdateBazaarListtoServer();                                           // 0x00407cea (PPC's and MMOBUGS's list's name; ours: SubmitBazaarItems. Sends the Entries whose price is not 0 to the server)
    void ToggleBzrItemActive(int, char);                                      // 0x00407d7e (Mac, PPC and MMOBUGS's list have bool; tried, 0 of 4: RebuildItemArray 0x00407293 passes the char field Active, and the conversion adds 5 bytes)
    void SelectBazaarSlotItem(int, CTextureAnimation*);                       // 0x004079c5 (Mac's, PPC's and MMOBUGS's list's name; ours: ProcessBazaarItemSelection(int, int). CInvSlot::HandleLButtonUp 0x00421e48 calls it on the bazaar window)
    virtual void Deactivate();                                                // 0x004075d0 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00407e47 (override of CSidlScreenWnd::WndNotification)
    virtual int PostDraw();                                                   // 0x00407615 (override of CXWnd::PostDraw; vtable +0x10)
    virtual int OnProcessFrame();                                             // 0x004076f8 (override of CXWnd::OnProcessFrame, vtable +0xac; the primary of eqgame's fold with CBazaarSearchWnd's, CCharacterCreation's and CPlayerNotesWnd's, all at 0x004076f8 -- defined in this class's file)

    // the members the ctor 0x004068b8 writes, names from its former stand-in CBazaarWnd_iw (masked-bytes work;
    // was char Unknown_CBazaarWnd[0x804 - sizeof(CSidlScreenWnd)])

    unsigned char Activated;          // +0x134  our local name isActive; 4 reads, 3 writes: CBazaarWnd, Activate
    char          Unknown135[0x3];    // +0x135  no access found
    int           SelectedSlot;       // +0x138  -1 none; WndNotification, UpdatePriceButtons
    char          Unknown13C[0x4];    // +0x13C  no access found
    unsigned int  Price;              // +0x140  SetMoneyButton 0x00407a6d, UpdateButtons 0x00407700
    int           MoneyButton;        // +0x144  ClickedMoneyButton argument; -1 none
    EQ_Item*      SelectedItem;       // +0x148  SelectBazaarSlotItem 0x004079c5 stores the chosen slot's item; WndNotification 0x00407e47, HandleTraderMsg 0x00406f95, StoreSelectedPrice 0x004077f9 read it
    CButtonWnd*   StartButton;        // +0x14C  GetChildItem("BZW_Start_Button"), xml Button
    CButtonWnd*   EndButton;          // +0x150  GetChildItem("BZW_End_Button"), xml Button
    CButtonWnd*   ClearButton;        // +0x154  GetChildItem("BZW_Clear_Button"), xml Button
    CButtonWnd*   SetPriceButton;     // +0x158  GetChildItem("BZW_SetPrice_Button"), xml Button
    CButtonWnd*   ListButton;         // +0x15C  GetChildItem("BZW_List_Button"), xml Button
    char          Unknown160[0x4];    // +0x160  no access found
    CButtonWnd*   AddButton;          // +0x164  GetChildItem("BZW_Add_Button"), xml Button
    CButtonWnd*   RemoveButton;       // +0x168  GetChildItem("BZW_Remove_Button"), xml Button
    CButtonWnd*   Money[4];           // +0x16C  GetChildItem("BZW_Money0") .. ("BZW_Money3"), xml Button: platinum, gold, silver, copper;
                                      //         SetMoneyButton, ClickedMoneyButton and WndNotification index them
    CStmlWnd*     BazaarText;         // +0x17C  GetChildItem("BZW_BazaarText"), xml STMLbox
    CInvSlotWnd*  BazaarSlot[80];     // +0x180  GetChildItem("BZR_BazaarSlot%d"), xml InvSlot
    BazaarEntry   Entries[80];        // +0x2C0  one row per BazaarSlot; Init 0x00406aef and RebuildItemArray 0x00407293 clear them
    char          IniPath[0x40];      // +0x7C0  CreateBZRIniFilename 0x00406b8f; passed to Get and WritePrivateProfileStringA
    char          TraderMode;         // +0x800  HandleTraderMsg sets 1 ("Bazaar Trader Mode *ON*") and 0 ("Bazaar Trader Mode *OFF*"); the ctor clears it;
                                      //         UpdatePriceButtons and WndNotification test it
    char          Unknown801[0x3];    // +0x801  no access found
};                                                                // 0x804 bytes

#define g_pBazaarWnd           g_0x0063d670   // 0x0063d670  new CBazaarWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CBazaarWnd* g_0x0063d670;   // g_pBazaarWnd

#endif // CBAZAARWND_H
