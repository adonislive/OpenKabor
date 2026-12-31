// CBankWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00404605 calls the CSidlScreenWnd ctor); `new 0x17c`; vtable 0x005e373c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CBANKWND_H
#define CBANKWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class EQPlayer;
class CButtonWnd;
class CInvSlotWnd;
class CLabel;
class CXWnd;
class CBankWnd : public CSidlScreenWnd {   // vtable 0x005e373c
public:
    CBankWnd(int* parent);
    void Init();                                                              // 0x00404749 (MMOBUGS's list's name; ours: _ResetBankWindowState. SelectedMoneyType = -1, UpdateTime = 0)
    void Deactivate(bool);                                                    // 0x00404877 (Mac, PPC and MMOBUGS's list: Deactivate(bool), next to Deactivate(void) 0x00404954; ours: Deactivate1. Hides the window, saves the PC, the banker's farewell when the bool is set)
    void ClickedMoneyButton(int, int);                                        // 0x00404aec
    int GetBankQtyFromCoinType(int);                                          // 0x00404c0d (MMOBUGS's list's name, there returning long; ours: GetBankCurrencyAmount. The bank's platinum / gold / silver / copper for coin type 0-3; does not use this)
    void UpdateMoneyDisplay();                                                // 0x00404c58
    void Activate(EQPlayer*);                                                       // 0x00404758 (ordinary member; not a base virtual)
    virtual void Deactivate();                                                // 0x00404954 (override of CXWnd::Deactivate)
    virtual int PostDraw();                                                   // 0x0040495c (override of CXWnd::PostDraw)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00404a60 (override of CSidlScreenWnd::WndNotification)
    virtual int OnProcessFrame();                                             // 0x004049f4 (override of CXWnd::OnProcessFrame; vtable +0xac)

    unsigned char Activated;          // +0x134  our local name bActive; 7 reads, 3 writes: CBankWnd, Activate
    char          Unknown135[0x3];    // +0x135  no access found
    int           SelectedMoneyType;  // +0x138  our local name selectedMoneyType; 2 reads, 3 writes: WndNotification 0x00404a60, Init 0x00404749
    unsigned int  UpdateTime;         // +0x13C  OnProcessFrame
    unsigned char SavedInvState;      // +0x140  our local name savedInvState; 1 reads, 1 writes: Activate, Deactivate
    char          Unknown141[0x3];    // +0x141  no access found
    CButtonWnd*   Money[4];           // +0x144  GetChildItem("BW_Money%d"), xml Button
    CLabel*       BankerName;         // +0x154  GetChildItem("BW_BankerName"), xml Label
    CInvSlotWnd*  BankSlot[8];        // +0x158  GetChildItem("BW_BankSlot%d"), xml InvSlot
    CXWnd*        DoneButton;         // +0x178  GetChildItem("DoneButton")

};                                                                // 0x17C bytes

#define g_pBankWnd             g_0x0063d654   // 0x0063d654  new CBankWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CBankWnd* g_0x0063d654;   // g_pBankWnd

#endif // CBANKWND_H
