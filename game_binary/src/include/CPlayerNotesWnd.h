// CPlayerNotesWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0042e779 calls the CSidlScreenWnd ctor); `new 0x13c`; vtable 0x005e6418.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPLAYERNOTESWND_H
#define CPLAYERNOTESWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CEditWnd;
class CPlayerNotesWnd : public CSidlScreenWnd {   // vtable 0x005e6418
public:
    CPlayerNotesWnd(int* parent);
    void SaveNotes();                                                         // 0x0042e9cd
    void AppendText(char*);                                                   // 0x0042ea6c
    void Activate();                                                          // 0x0042e915 (ordinary member; not a base virtual)
    virtual int Draw();                                                       // 0x00413b14 (vtable slot 3: eqgame's shared return-0 Draw, folded)
    virtual void Deactivate();                                                // 0x0042e95c (override of CXWnd::Deactivate)
    virtual int OnProcessFrame();                                             // 0x004076f8 (vtable slot 43: eqgame's shared OnProcessFrame (base call, return 0), folded)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0042e981 (override of CSidlScreenWnd::WndNotification)

    virtual ~CPlayerNotesWnd();                                               // 0x0042e8d4

    unsigned char Activated;         // +0x134  our local name m_active; 0 reads, 3 writes: CPlayerNotesWnd, Activate
    char          Unknown135[0x3];   // +0x135  no access found
    CEditWnd*     PlayerNotesInput;  // +0x138  GetChildItem("PlayerNotesInput"), xml Editbox
};                                                                // 0x13C bytes

#define g_pPlayerNotesWnd      g_0x0063d6a0   // 0x0063d6a0  new CPlayerNotesWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CPlayerNotesWnd* g_0x0063d6a0;   // g_pPlayerNotesWnd

#endif // CPLAYERNOTESWND_H
