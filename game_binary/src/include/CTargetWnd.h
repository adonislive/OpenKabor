// CTargetWnd.h -- shared class header.
// Layout + addresses: (its inline CSidlScreenWnd -> CSidlScreenWnd.h).
// Real polymorphic class; no user-declared destructor (as CTimeLeftWnd).
#ifndef CTARGETWND_H
#define CTARGETWND_H

#include "CSidlScreenWnd.h"

class CTargetWnd : public CSidlScreenWnd {   // vtable 0x005e6f68
public:
    CTargetWnd(CXWnd* parent);        // 0x0043770b
    void Activate();                  // 0x0043777f  non-virtual (direct-called)
    virtual void Deactivate();        // vtable slot 34 (shared folded body 0x00419e3c; no CTargetWnd file)

    unsigned char Activated;        // +0x134  Activate sets it; the ctor clears it; the scan finds no reader
    char          Unknown135[0x3];  // +0x135  no access found

};

#define g_pTargetWnd           g_0x0063d624   // 0x0063d624  new CTargetWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CTargetWnd* g_0x0063d624;   // g_pTargetWnd

#endif // CTARGETWND_H
