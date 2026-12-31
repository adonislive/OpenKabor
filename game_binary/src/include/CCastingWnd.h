// CCastingWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0040a0aa calls the CSidlScreenWnd ctor); vtable 0x005e40a8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCASTINGWND_H
#define CCASTINGWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CCastingWnd : public CSidlScreenWnd {   // vtable 0x005e40a8
public:
    CCastingWnd(int* parent);
    virtual void Deactivate();                                                // 0x00419e3c (override of CXWnd::Deactivate, vtable +0x88; eqgame folds it with CExploreModeWnd::Deactivate -- defined in that file)
    virtual int OnProcessFrame();                                             // 0x0040a10f (override of CXWnd::OnProcessFrame; vtable +0xac)

    unsigned char Activated;        // +0x134  set by Activate, cleared by Deactivate; the selector buttons and Escape read it. Zeal Activated
    char          Unknown135[0x3];  // +0x135  no access found
};

#define g_pCastingWnd          g_0x0063d644   // 0x0063d644  new CCastingWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CCastingWnd* g_0x0063d644;   // g_pCastingWnd

#endif // CCASTINGWND_H
