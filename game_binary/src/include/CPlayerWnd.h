// CPlayerWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0042ed15 calls the CSidlScreenWnd ctor); `new 0x14c`; vtable 0x005e651c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPLAYERWND_H
#define CPLAYERWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWnd;
class CContextMenu;
class CPlayerWnd : public CSidlScreenWnd {   // vtable 0x005e651c
public:
    CPlayerWnd(int* parent);
    void Activate();                                                          // 0x0042edc7
    void Init();                                                              // 0x0042edb8 (MMOBUGS's list's name; ours: Activate2)
    void CreateLocalMenu();                                                   // 0x0042ef32
    void UpdateContextMenu();                                                 // 0x0042f03f (MMOBUGS's list's name; ours: CheckMenuItem)
    virtual int Draw();                                                       // 0x0042ede3 (override of CXWnd::Draw)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0042ef01 (override of CSidlScreenWnd::WndNotification)
    virtual void LoadIniInfo();                                               // 0x0042f05a (override of CSidlScreenWnd::LoadIniInfo)
    virtual void StoreIniInfo();                                              // 0x0042f0f9 (override of CSidlScreenWnd::StoreIniInfo)
    virtual void Deactivate();                                                // 0x00419e3c (override of CXWnd::Deactivate, vtable +0x88; eqgame folds it with CExploreModeWnd::Deactivate -- defined in that file)
    virtual int OnProcessFrame();                                             // 0x0042ee3a (override of CXWnd::OnProcessFrame; vtable +0xac)

    unsigned char Activated;        // +0x134  our local name bActive; 1 reads, 2 writes: CPlayerWnd, _Activate
    unsigned char DrawLassoFlag;    // +0x135  our local name drawLassoFlag; Init 0x0042edb8 clears it; OnProcessFrame 0x0042ee3a clears it when set and sets it while auto attack is on, so it alternates each frame; Draw 0x0042ede3 reads it
    char          Unknown136[0x2];  // +0x136  no access found
    CXWnd*        PetHP;            // +0x138  GetChildItem("PetHP")
    unsigned int  LastUpdateTime;   // +0x13C  Init 0x0042edb8 zeroes it; OnProcessFrame 0x0042ee3a shows or hides PetHP once more than 0x1F4 (500) ms have passed since this time, then stores the frame timer here
    CContextMenu* Menu;             // +0x140  our local name m_menu; CreateLocalMenu builds it (new CContextMenu), CheckMenuItem
    unsigned char ShowPetHP;        // +0x144  our local name showPetHP; the ctor 0x0042ed15 sets it to 1 (when the window has its SidlPiece); LoadIniInfo 0x0042f05a reads it from the ini and StoreIniInfo 0x0042f0f9 writes it there; WndNotification 0x0042ef01 toggles it; UpdateContextMenu 0x0042f03f checks the menu item from it; OnProcessFrame 0x0042ee3a shows PetHP only while it is set
    char          Unknown145[0x3];  // +0x145  no access found
    int           CheckedItem;      // +0x148  our local name m_checkedItem; 1 reads, 1 writes: CreateLocalMenu, CContextMenu_CheckMenuItem

};                                                                // 0x14C bytes

#define g_pPlayerWnd           g_0x0063d630   // 0x0063d630  new CPlayerWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CPlayerWnd* g_0x0063d630;   // g_pPlayerWnd

#endif // CPLAYERWND_H
