// CLoadskinWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00425e1d calls the CSidlScreenWnd ctor); `new 0x144`; vtable 0x005e5ba8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CLOADSKINWND_H
#define CLOADSKINWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWnd;
class CButtonWnd;
class CListWnd;
class CLoadskinWnd : public CSidlScreenWnd {   // vtable 0x005e5ba8
public:
    CLoadskinWnd(int* parent);
    void UpdateSkinList();                                                    // 0x00425f6a
    void Activate();                                                          // 0x0042600d (ordinary member; not a base virtual)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00426032 (override of CSidlScreenWnd::WndNotification)
    virtual void Deactivate();                                                // 0x00419e3c (vtable slot 34: eqgame's shared Deactivate, folded)

    unsigned char Activated;        // +0x134  our local name isActive; 0 reads, 2 writes: CLoadskinWnd, Activate
    char          Unknown135[0x3];  // +0x135  no access found
    CButtonWnd*   LoadButton;       // +0x138  GetChildItem("LoadButton")
    CButtonWnd*   INIButton;        // +0x13C  GetChildItem("INIButton")
    CListWnd*     SkinList;         // +0x140  GetChildItem("SkinList")

    virtual ~CLoadskinWnd();                                              // 0x00425f5f (deleting 0x00425f43)
};                                                                // 0x144 bytes

#define g_pLoadskinWnd         g_0x0063d60c   // 0x0063d60c  new CLoadskinWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CLoadskinWnd* g_0x0063d60c;   // g_pLoadskinWnd

#endif // CLOADSKINWND_H
