// CInventoryWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0042128f calls the CSidlScreenWnd ctor); `new 0x1e8`; vtable 0x005e5884.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CINVENTORYWND_H
#define CINVENTORYWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CXWnd;
class CStaticAnimationTemplate;
class CInventoryWnd : public CSidlScreenWnd {   // vtable 0x005e5884
public:
    CInventoryWnd(int* parent);
    void Init();                                                              // 0x00421498 (MMOBUGS's list's name; ours: UpdateInventoryWindowTimer)
    void DestroyHeld();                                                       // 0x00421637
    void ClickedMoneyButton(int, int);                                        // 0x00421876
    int GetInventoryQtyFromCoinType(int);                                     // 0x00421991 (MMOBUGS's list's name; ours: GetCurrencyAmount__)
    void UpdateMoneyDisplay();                                            // 0x004219dc (Mac's, PPC's and MMOBUGS's list's name; ours: UpdateCurrencyDisplays)
    void Activate();                                                          // 0x004214aa (ordinary member; not a base virtual)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x004216d7 (override of CSidlScreenWnd::WndNotification)
    virtual int HandleLButtonUp(int, int, unsigned int);                      // 0x004217c8 (override of CXWnd::HandleLButtonUp)
    virtual int Draw();                                                       // 0x00413b14 (override of CXWnd::Draw, vtable +0x0c; eqgame folds it with the return-0 function there -- defined in that file)
    virtual void Deactivate();                                                // 0x00421539 (override of CXWnd::Deactivate; vtable +0x88)
    virtual int OnProcessFrame();                                             // 0x00421570 (override of CXWnd::OnProcessFrame; vtable +0xac)

    unsigned char   Activated;        // +0x134  our local name isActive; 10 reads, 3 writes: CBankWnd_Activate, CHotButtonWnd_DoHotButton
    char            Unknown135[0x3];  // +0x135  no access found
    int             MoneyButton;      // +0x138  ClickedMoneyButton argument; -1 none
    CButtonWnd*     Money[4];         // +0x13C  GetChildItem("IW_Money%d"), xml Button
    CXWnd*          InvSlot[29];      // +0x14C  GetChildItem("InvSlot%d")
    char            Unknown1C0[0x4];  // +0x1C0  no access found
    CXWnd*          AltAdvLabel;      // +0x1C4  GetChildItem("AltAdvLabel")
    CXWnd*          AltAdvGauge;      // +0x1C8  GetChildItem("AltAdvGauge")
    CButtonWnd*     Destroy;          // +0x1CC  GetChildItem("IW_Destroy"), xml Button
    CButtonWnd*     Skills;           // +0x1D0  GetChildItem("IW_Skills"), xml Button
    CButtonWnd*     AltAdvBtn;        // +0x1D4  GetChildItem("IW_AltAdvBtn"), xml Button
    CXWnd*          DoneButton;       // +0x1D8  GetChildItem("DoneButton")
    CStaticAnimationTemplate* ClassAnim;   // +0x1DC  our local name classAnim; 4 reads, 1 writes: Activate, CInventoryWnd
    CSidlScreenWnd* CharacterView;    // +0x1E0  GetChildItem("IW_CharacterView"), xml Screen
    unsigned int    LastUpdateTime;   // +0x1E4  OnProcessFrame 0x00421570: clock > this + 0xC8

    virtual ~CInventoryWnd();                                             // 0x0042148d (deleting 0x00421471)
};                                                                // 0x1E8 bytes

#define g_pInventoryWnd        g_0x0063d650   // 0x0063d650  new CInventoryWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CInventoryWnd* g_0x0063d650;   // g_pInventoryWnd

#endif // CINVENTORYWND_H
