// CMerchantWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00426d4c calls the CSidlScreenWnd ctor); `new 0x3e4`; vtable 0x005e5db0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CMERCHANTWND_H
#define CMERCHANTWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class EQPlayer;
class EQ_Item;
class EQ_Equipment;
class EQ_Note;
class EQ_Container;
class CButtonWnd;
class CInvSlotWnd;
class CLabel;
class CXWnd;
struct sell_msg;   // Packets.h (message 0x4027)
class CMerchantWnd : public CSidlScreenWnd {   // vtable 0x005e5db0
public:
    void FinishSellingItem(sell_msg* msg);   // 0x00427df8
    void HandleBuy(int quantity);   // 0x00427321
    CMerchantWnd(int* parent);
    void Init();                                                              // 0x00426ee0 (MMOBUGS's list's name; ours: ResetMerchantWindow)
    void HandleSell(int);                                                     // 0x0042751c
    void UpdateBuySellButtons();                                              // 0x004275ad (MMOBUGS's list's name; ours: UpdateMerchantWindowVisibility)
    void SelectBuySellSlot(int, CTextureAnimation*);                          // 0x00427614
    void DisplayBuyOrSellPrice(bool, EQ_Item*);                               // 0x00427735
    void RequestBuyItem(int);                                                 // 0x00427902
    void FinishBuyingItem(sell_msg* msg);                                             // 0x00427ad6
    void RequestSellItem(int);                                                // 0x00427c83
    void AddEquipmentToMercArray(EQ_Equipment*);                              // 0x00428317
    void AddNoteToMercArray(EQ_Note*);                                        // 0x004283d8
    void AddContainerToMercArray(EQ_Container*);                              // 0x0042849d
    void ClearMerchantSlot(int);                                              // 0x00428575
    void Activate(EQPlayer*, float);                                                // 0x00426f18 (ordinary member; not a base virtual)
    virtual int PostDraw();                                                   // 0x004270dc (override of CXWnd::PostDraw; vtable slot 4)
    virtual void Deactivate();                                                // 0x00426faf (override of CXWnd::Deactivate)
    virtual int OnProcessFrame();                                             // 0x004271bf (override of CXWnd::OnProcessFrame; vtable slot 43)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00427299 (override of CSidlScreenWnd::WndNotification)

    unsigned char Activated;          // +0x134  Zeal: 1 = activated, 0 = deactivated
    char          Unknown135[0x3];    // +0x135  no access found
    unsigned int  NextCheckTime;      // +0x138  our local name nextCheckTime; Init 0x00426ee0 clears it; OnProcessFrame 0x004271bf compares the unsigned frame timer with it (hence unsigned) and, once the timer reaches it, sets it 500 ms ahead
    unsigned char InventoryWasOpen;   // +0x13C  Activate saves the inventory window Activated; Deactivate closes it only if this is 0
    char          Unknown13D[0x3];    // +0x13D  no access found
    EQ_Item*      Items[80];          // +0x140  our local items[80]: the merchant's items (AddEquipmentToMercArray, AddNoteToMercArray, AddContainerToMercArray); ends exactly at MerchantGreed
    float         MerchantGreed;      // +0x280  Zeal
    int           InventoryItemSlot;  // +0x284  Zeal
    EQ_Item**     SelectedSlot;       // +0x288  our local name selectedSlot: the selected slot, in Items or the character's inventory (SelectBuySellSlot); 10 reads, 6 writes: RequestBuyItem, SelectBuySellSlot
    CLabel*       MerchantName;       // +0x28C  GetChildItem("MW_MerchantName"), xml Label
    CButtonWnd*   SelectedItem;       // +0x290  GetChildItem("MW_SelectedItem"), xml Button
    CButtonWnd*   BuyButton;          // +0x294  GetChildItem("MW_Buy_Button"), xml Button
    CButtonWnd*   SellButton;         // +0x298  GetChildItem("MW_Sell_Button"), xml Button
    CInvSlotWnd*  MerchantSlot[80];   // +0x29C  GetChildItem("MW_MerchantSlot%d"), xml InvSlot
    CXWnd*        DoneButton;         // +0x3DC  GetChildItem("DoneButton")
    CXWnd*        MerchantSlotsWnd;   // +0x3E0  GetChildItem("MerchantSlotsWnd")

};                                                                // 0x3E4 bytes

#define g_pMerchantWnd         g_0x0063d664   // 0x0063d664  new CMerchantWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CMerchantWnd* g_0x0063d664;   // g_pMerchantWnd

#endif // CMERCHANTWND_H
