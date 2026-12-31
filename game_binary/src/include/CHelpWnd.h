// CHelpWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0041f57b calls the CSidlScreenWnd ctor); `new 0x54c`; vtable 0x005e5574.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CHELPWND_H
#define CHELPWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWnd;
class CStmlWnd;
class CHelpWnd : public CSidlScreenWnd {   // vtable 0x005e5574
public:
    virtual ~CHelpWnd();
    CHelpWnd(int* parent);
    void SetFile(char*);                                                      // 0x0041f6ef
    virtual int HandleKeyboardMsg(unsigned int, unsigned int, bool);          // 0x0041f731 (override of CXWnd::HandleKeyboardMsg; vtable slot 26)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0041f7c4 (override of CSidlScreenWnd::WndNotification)
    virtual void Deactivate();                                                // 0x00419e3c (vtable slot 34: eqgame's shared Deactivate, folded)
    virtual int OnProcessFrame();                                             // 0x0041f85a (override of CXWnd::OnProcessFrame; vtable slot 43)

    unsigned char Activated;          // +0x134  set by Activate, cleared by Deactivate; the selector buttons and Escape read it. Zeal Activated
    char          Unknown135[0x3];    // +0x135  no access found
    CStmlWnd*     Display;            // +0x138  GetChildItem("Display")
    CXWnd*        BackButton;         // +0x13C  GetChildItem("BackButton")
    CXWnd*        Contents;           // +0x140  GetChildItem("Contents")
    CXStr         Unknown144;         // +0x144  the dtor frees it
    unsigned int  LastUpdateTime;     // +0x148  OnProcessFrame: now - this > 250
    unsigned char SzFile;             // +0x14C  our local name szFile; SetFile stores it; WndNotification reads it, as field_14c, and gives it to the text window
    char          Unknown14D[0x3FF];  // +0x14D  no access found

};                                                                // 0x54C bytes

#define g_pHelpWnd             g_0x0063d5e8   // 0x0063d5e8  new CHelpWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CHelpWnd* g_0x0063d5e8;   // g_pHelpWnd

#endif // CHELPWND_H
