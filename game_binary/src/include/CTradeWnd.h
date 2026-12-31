// CTradeWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x004390da calls the CSidlScreenWnd ctor); `new 0x214`; vtable 0x005e737c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctor / dtor definers on stand-ins,
// overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CTRADEWND_H
#define CTRADEWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class EQPlayer;
class CButtonWnd;
class CInvSlotWnd;
class CLabel;
struct EQ_Container;   // the definer's own type
class EQ_Note;   // the definer's own type
class EQ_Item;
class EQ_Equipment;
class CTradeWnd : public CSidlScreenWnd {   // vtable 0x005e737c
public:
    void AddEquipmentToHisTradeArray(EQ_Equipment* src);   // 0x00439933
    void AddNoteToHisTradeArray(EQ_Note* src);   // 0x00439a99
    void AddContainerToHisTradeArray(EQ_Container* src);   // 0x00439bcf
    void DeleteItemFromHisTradeArray(int slot);   // 0x00439cdc
    CTradeWnd(int* parent);
    void Init();                                                              // 0x00439293 (MMOBUGS's list's name; ours: MoveMoney)
    void Activate(EQPlayer*, bool);                                               // 0x004392c9
    void ClickedCancelButton();                                               // 0x00439600
    void ClickedTradeButton();                                                // 0x0043964e
    void ClickedMoneyButton(int);                                             // 0x004396a4 (Mac's, PPC's and MMOBUGS's list's name; ours: HandleCurrencyTrade)
    void UpdateTradeDisplay();                                                // 0x0043971d
    bool IsMyTradeSlot(int, bool*);                                           // 0x00439872 (MMOBUGS's list's name; ours: IsTradeSlot)
    void TradeItemChanged(int, int);                                          // 0x004398b9
    void CompleteTrade();                                                     // 0x00439902
    void DropItemIntoTrade();                                                 // 0x00439d48
    void DropMoneyIntoTrade();                                                // 0x00439e9a
    void SetMyReadyTrade(bool);                                               // 0x00439f12 (MMOBUGS's list's name; ours: SetTradeAcceptState)
    void SetHisReadyTrade(bool);                                              // 0x00439f24 (Mac's, PPC's and MMOBUGS's list's name; ours: UpdateTradeDisplay(char))
    void SetHisMoney(int, int);                                               // 0x00439f43 (Mac's, PPC's and MMOBUGS's list's name; ours: SetTradeMoneyAmount)
    virtual void Deactivate();                                                // 0x004393a7 (override of CXWnd::Deactivate)
    virtual int PostDraw();                                                   // 0x0043948e (override of CXWnd::PostDraw)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x004395a5 (override of CSidlScreenWnd::WndNotification)
    virtual int OnProcessFrame();                                             // 0x00439526 (override of CXWnd::OnProcessFrame; vtable slot 43)

    unsigned char Activated;         // +0x134  Zeal
    char          Unknown135[0x3];   // +0x135  no access found
    unsigned int  UpdateTime;        // +0x138  OnProcessFrame compares it with the clock
    unsigned char InventoryWasOpen;  // +0x13C  Activate saves the inventory window Activated; Deactivate closes it only if this is 0
    char          Unknown13D[0x3];   // +0x13D  no access found
    CButtonWnd*   HisMoney[4];       // +0x140  GetChildItem("TRDW_HisMoney%d"), xml Button
    CButtonWnd*   MyMoney[4];        // +0x150  GetChildItem("TRDW_MyMoney%d"), xml Button
    CButtonWnd*   TradeButton;       // +0x160  GetChildItem("TRDW_Trade_Button"), xml Button
    CButtonWnd*   CancelButton;      // +0x164  GetChildItem("TRDW_Cancel_Button"), xml Button
    CLabel*       HisName;           // +0x168  GetChildItem("TRDW_HisName"), xml Label
    CLabel*       MyName;            // +0x16C  GetChildItem("TRDW_MyName"), xml Label
    CInvSlotWnd*  TradeSlot[16];     // +0x170  GetChildItem("TRDW_TradeSlot%d"), xml InvSlot
    int           HisMoneyAmount[4]; // +0x1B0  platinum, gold, silver, copper: SetHisMoney 0x00439f43 stores it by coin, called by the message handler msg_trade_money 0x004e6f35; Init 0x00439293 clears it
    int           MyMoneyAmount[4];  // +0x1C0  platinum, gold, silver, copper (Zeal MyPlatinum, MyGold, MySilver, MyCopper): CEverQuest::MoveMoney, CGiveWnd's display
    EQ_Item*      TradeArray[16];    // +0x1D0  0..7 mine, 8..15 his (Zeal: GiveItems, ReceiveItems); the Add*ToHisTradeArray methods store at 8 + slot,
                                     //         a bag in it by (slot - 0x1E) / 10 + 8 below 16; Deactivate frees all 16
    unsigned char AcceptState;       // +0x210  our local name acceptState; 1 reads, 2 writes: SetHisReadyTrade 0x00439f24, Init 0x00439293 (read by UpdateTradeDisplay 0x0043971d)
    unsigned char DisplayState;      // +0x211  our local name displayState; 3 reads, 2 writes: SetMyReadyTrade 0x00439f12, Init 0x00439293 (read by ClickedTradeButton 0x0043964e, UpdateTradeDisplay 0x0043971d)
    char          Unknown212[0x2];   // +0x212  no access found

};                                                                // 0x214 bytes

#define g_pTradeWnd            g_0x0063d668   // 0x0063d668  new CTradeWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CTradeWnd* g_0x0063d668;   // g_pTradeWnd

#endif // CTRADEWND_H
