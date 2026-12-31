// CBreathWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00408bee calls the CSidlScreenWnd ctor); `new 0x13c`; vtable 0x005e3d9c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CBREATHWND_H
#define CBREATHWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CBreathWnd : public CSidlScreenWnd {   // vtable 0x005e3d9c
public:
    CBreathWnd(int* parent);
    void Init();                                                              // 0x00408c5a (MMOBUGS's list's name; ours: UpdateBreathWindowTimer. Sets LastTimer to the game time)
    void Activate();                                                          // 0x00408c6c (ordinary member; not a base virtual)
    virtual int OnProcessFrame();                                             // 0x00408c7d (override of CXWnd::OnProcessFrame)
    virtual void Deactivate();                                                // 0x00419e3c (override of CXWnd::Deactivate, vtable +0x88; eqgame folds it with CExploreModeWnd::Deactivate -- defined in that file)

    unsigned char Activated;        // +0x134  our local name m_active; 1 reads, 2 writes: CBreathWnd, Activate
    char          Unknown135[0x3];  // +0x135  no access found
    int           LastTimer;        // +0x138  our local name m_lastTimer; 1 reads, 2 writes: OnProcessFrame 0x00408c7d, Init 0x00408c5a

};                                                                // 0x13C bytes

#define g_pBreathWnd           g_0x0063d620   // 0x0063d620  new CBreathWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CBreathWnd* g_0x0063d620;   // g_pBreathWnd

#endif // CBREATHWND_H
