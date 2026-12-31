// CRaidOptionsWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0042f6db calls the CSidlScreenWnd ctor); `new 0x198`; vtable 0x005e6724.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CRAIDOPTIONSWND_H
#define CRAIDOPTIONSWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CComboWnd;
class CLabel;
class CListWnd;
class CXWnd;
class CRaidOptionsWnd : public CSidlScreenWnd {   // vtable 0x005e6724
public:
    CRaidOptionsWnd(int* parent);
    void Init();                                                              // 0x0042f88e (MMOBUGS's list's name; ours: InitializeRaidOptionsWindow)
    void AddLooterToList(const char*);                                        // 0x0042f8d7
    void ClearLooterList();                                                   // 0x0042f943
    void UpdateComponents();                                                  // 0x0042f99d (Mac's and MMOBUGS's list's name; ours: UpdateRaidOptionsUI)
    void InitializeClassColors();                                             // 0x0042fba2 (Mac's, PPC's and MMOBUGS's list's name; ours: InitializeClassColor)
    void Activate();                                                          // 0x0042f8b2 (ordinary member; not a base virtual)
    virtual int OnProcessFrame();                                             // 0x0042f95b (override of CXWnd::OnProcessFrame)
    virtual void Deactivate();                                                // 0x0042ffe1 (vtable slot 34: eqgame folds it with CRaidWnd::Deactivate, same code)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0042fa76 (override of CSidlScreenWnd::WndNotification)

    unsigned char Activated;                        // +0x134  our local name isActive; Activate 0x0042f8b2 sets it; the ctor 0x0042f6db (when the window has its SidlPiece) and Deactivate 0x0042ffe1 (the fold it shares with CRaidWnd) clear it
    char          Unknown135[0x3];                  // +0x135  no access found
    CListWnd*     RAIDOPTIONSLooterList;            // +0x138  GetChildItem("RAIDOPTIONS_LooterList"), xml Listbox
    CLabel*       RAIDOPTIONSLooterListLabel;       // +0x13C  GetChildItem("RAIDOPTIONS_LooterListLabel"), xml Label
    CLabel*       RAIDOPTIONSCurrentLootTypeLabel;  // +0x140  GetChildItem("RAIDOPTIONS_CurrentLootTypeLabel"), xml Label
    CLabel*       RAIDOPTIONSCurrentLootType;       // +0x144  GetChildItem("RAIDOPTIONS_CurrentLootType"), xml Label
    CLabel*       RAIDOPTIONSSetLootTypeLabel;      // +0x148  GetChildItem("RAIDOPTIONS_SetLootTypeLabel"), xml Label
    CComboWnd*    RAIDOPTIONSSetLootTypeCombo;      // +0x14C  GetChildItem("RAIDOPTIONS_SetLootTypeCombo"), xml Combobox
    CLabel*       RAIDOPTIONSClassColorLabel;       // +0x150  GetChildItem("RAIDOPTIONS_ClassColorLabel"), xml Label
    CButtonWnd*   RAIDOPTIONSClassColor[15];        // +0x154  GetChildItem("RAIDOPTIONS_ClassColor%d"), xml Button
    CXWnd*        ColorPickButton;                  // +0x190  WndNotification stores the class colour button that opened the colour picker; the reply writes that button and clears this
    int           LastUpdateTime;                   // +0x194  our local name lastUpdateTime; OnProcessFrame 0x0042f95b calls UpdateComponents 0x0042f99d once more than 250 ms have passed since this time, then stores the frame timer here

};                                                                // 0x198 bytes

#define g_pRaidOptionsWnd      g_0x0063d61c   // 0x0063d61c  new CRaidOptionsWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CRaidOptionsWnd* g_0x0063d61c;   // g_pRaidOptionsWnd

#endif // CRAIDOPTIONSWND_H
