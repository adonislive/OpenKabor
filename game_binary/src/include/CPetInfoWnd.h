// CPetInfoWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0042cbd6 calls the CSidlScreenWnd ctor); vtable 0x005e6210.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPETINFOWND_H
#define CPETINFOWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWnd;
class CButtonWnd;
class CPetInfoWnd : public CSidlScreenWnd {   // vtable 0x005e6210
public:
    CPetInfoWnd(int* parent);
    void Update();                                                            // 0x0042cd31
    CButtonWnd* GetButton(int);                                               // 0x0042d134
    void Activate();                                                          // 0x0042cd0e (ordinary member; not a base virtual)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0042cf57 (override of CSidlScreenWnd::WndNotification)
    virtual void Deactivate();                                                // 0x00419e3c (vtable slot 34: eqgame's shared Deactivate, folded)
    virtual int OnProcessFrame();                                             // 0x0042d101 (override of CXWnd::OnProcessFrame; vtable slot 43)

    unsigned char Activated;        // +0x134  set by Activate, cleared by Deactivate; the selector buttons and Escape read it. Zeal Activated
    char          Unknown135[0x3];  // +0x135  no access found
    int           LastUpdateTime;   // +0x138  our local name lastUpdateTime; 1 reads, 1 writes: OnProcessFrame
    CXWnd*        AttackButton;     // +0x13C  GetChildItem("AttackButton")
    CXWnd*        BackButton;       // +0x140  GetChildItem("BackButton")
    CXWnd*        SitButton;        // +0x144  GetChildItem("SitButton")
    CXWnd*        LostButton;       // +0x148  GetChildItem("LostButton")
    CXWnd*        GuardButton;      // +0x14C  GetChildItem("GuardButton")
    CXWnd*        FollowButton;     // +0x150  GetChildItem("FollowButton")
    CXWnd*        TauntButton;      // +0x154  GetChildItem("TauntButton")
    char          Unknown158[0x4];  // +0x158  no access found
};

#define g_pPetInfoWnd          g_0x0063d5f0   // 0x0063d5f0  new CPetInfoWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CPetInfoWnd* g_0x0063d5f0;   // g_pPetInfoWnd

#endif // CPETINFOWND_H
