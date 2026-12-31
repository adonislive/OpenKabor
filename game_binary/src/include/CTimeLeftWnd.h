// CTimeLeftWnd.h -- shared class header.
// Real polymorphic class.
#ifndef CTIMELEFTWND_H
#define CTIMELEFTWND_H

#include "CLabel.h"
#include "Interlocked.h"

#include "CXStr.h"

class CTimeLeftWnd : public CLabel {   // vtable 0x005e7170
public:
    CTimeLeftWnd(CXWnd* parent, long seconds);  // 0x00437c5b
    // no user-declared destructor: the compiler generates the virtual
    // ~CTimeLeftWnd 0x00437d41 and the slot-1 scalar-deleting dtor 0x00437d25 in the ctor's TU
    void Activate();                            // 0x00437d8b  non-virtual (direct-called)
    virtual void Deactivate();                  // 0x00437d9c  slot 34
    virtual int Draw();                         // 0x00437dad  slot 3
    virtual int OnProcessFrame();               // 0x00437e49  slot 43

    int   StartTime;        // +0x104  our header
    int   EndTime;          // +0x108  our header
    CXStr TimeStr;          // +0x10C  our header
    int   Color;            // +0x110  our header
    char  Active;           // +0x114  our header
    char  Unknown115[0x3];  // +0x115  no access found

};

#define g_pTimeLeftWnd         g_0x0063d6a8   // 0x0063d6a8  new CTimeLeftWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CTimeLeftWnd* g_0x0063d6a8;   // g_pTimeLeftWnd

#endif // CTIMELEFTWND_H
