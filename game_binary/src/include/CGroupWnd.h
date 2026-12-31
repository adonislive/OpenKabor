// CGroupWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0041eebf calls the CSidlScreenWnd ctor); `new 0x170`; vtable 0x005e5470.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CGROUPWND_H
#define CGROUPWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWnd;
class CContextMenu;
class CGroupWnd : public CSidlScreenWnd {   // vtable 0x005e5470
public:
    void SetInvited(char invited);   // 0x0041f05c
    CGroupWnd(int* parent);
    void KeyMapUpdated();                                                     // 0x0041f29c (file label CGroupWnd_KeyMapUpdated -- the definer renamed from its local CXWnd::SetKeyTooltip)
    void CreateLocalMenu();                                                   // 0x0041f30d
    void Init();   // 0x0041f001 (MMOBUGS's list's name, by elimination; ours: the free function CGroupWnd_UpdateButtons)
    void UpdateContextMenu();                                                     // 0x0041f41a (MMOBUGS's list's name; ours: CheckMenuItem)
    void Activate();                                                          // 0x0041f006 (ordinary member; not a base virtual)
    void UpdateButtons();                                                     // 0x0041f06e (Mac __ZN9CGroupWnd13UpdateButtonsEv, GroupWnd.o)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0041f20b (override of CSidlScreenWnd::WndNotification)
    virtual void LoadIniInfo();                                               // 0x0041f435 (override of CSidlScreenWnd::LoadIniInfo)
    virtual void StoreIniInfo();                                              // 0x0041f4d4 (override of CSidlScreenWnd::StoreIniInfo)
    virtual int Draw();                                                       // 0x00413b14 (override of CXWnd::Draw, vtable +0x0c; eqgame folds it with the return-0 function there -- defined in that file)
    virtual void Deactivate();                                                // 0x00419e3c (override of CXWnd::Deactivate, vtable +0x88; eqgame folds it with CExploreModeWnd::Deactivate -- defined in that file)
    virtual int OnProcessFrame();                                             // 0x0041f029 (override of CXWnd::OnProcessFrame; vtable +0xac)

    unsigned char Activated;         // +0x134  our local name IsActive; 1 reads, 2 writes: CGroupWnd, Activate
    char          Unknown135[0x3];   // +0x135  no access found
    CXWnd*        InviteButton;      // +0x138  GetChildItem("InviteButton")
    CXWnd*        DisbandButton;     // +0x13C  GetChildItem("DisbandButton")
    CXWnd*        FollowButton;      // +0x140  GetChildItem("FollowButton")
    CXWnd*        DeclineButton;     // +0x144  GetChildItem("DeclineButton")
    CXWnd*        PetGauge[5];       // +0x148  GetChildItem("PetGauge%d")
    unsigned int  LastUpdateTime;    // +0x15C  OnProcessFrame: timer - this > 250
    CContextMenu*         LocalMenu;         // +0x160  our local m_menu; CreateLocalMenu
    unsigned char ShowPets;          // +0x164  ctor 1; menu item 0x32 toggles it; UpdateButtons shows PetGauge only while set
    char          Unknown165[0x3];   // +0x165  no access found
    int           ShowPetsMenuItem;  // +0x168  CreateLocalMenu 0x0041f30d stores the AddMenuItem 0x00417910 result; UpdateContextMenu 0x0041f41a
    unsigned char IsInvited;         // +0x16C  SetInvited; UpdateButtons
    char          Unknown16D[0x3];   // +0x16D  no access found

};                                                                // 0x170 bytes

#define g_pGroupWnd            g_0x0063d608   // 0x0063d608  new CGroupWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CGroupWnd* g_0x0063d608;   // g_pGroupWnd

#endif // CGROUPWND_H
