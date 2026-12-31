// CSelectorWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00431f37 calls the CSidlScreenWnd ctor); vtable 0x005e692c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSELECTORWND_H
#define CSELECTORWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CSelectorWnd : public CSidlScreenWnd {   // vtable 0x005e692c
public:
    CSelectorWnd(int* parent);
    void KeyMapUpdated();                                                     // 0x004322a2
    void Activate();                                                          // 0x0043210d (ordinary member; not a base virtual)
    virtual void Deactivate();                                                // 0x00432129 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00432245 (override of CSidlScreenWnd::WndNotification)
    virtual int OnProcessFrame();                                             // 0x0043213a (override of CXWnd::OnProcessFrame; vtable slot 43)

    CButtonWnd*   ToggleButton[9];        // +0x134  GetChildItem("SELW_CastSpellToggleButton"), Actions, Inventory, PetInfo, Friends, Options, Hotbox, Buff,
                                          //         Help (SELW_<name>ToggleButton), xml Button; OnProcessFrame checks each from its window's Activated
    int           KeyIndices[9];          // +0x158  our local keyIndices[9]; ends exactly at +0x17C
    int           LastTimer;              // +0x17C  our local name lastTimer; the ctor 0x00431f37 zeroes it (when the window has its SidlPiece); OnProcessFrame 0x0043213a sets the toggle buttons once 250 ms have passed since this time, then stores the frame timer here
    unsigned char Activated;              // +0x180  set by Activate, cleared by Deactivate; the selector buttons and Escape read it. Zeal Activated
    char          Unknown181[0x3];        // +0x181  no access found
};

#define g_pSelectorWnd         g_0x0063d66c   // 0x0063d66c  new CSelectorWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CSelectorWnd* g_0x0063d66c;   // g_pSelectorWnd

#endif // CSELECTORWND_H
