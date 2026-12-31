// CNoteWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x004293b6 calls the CSidlScreenWnd ctor); `new 0x548`; vtable 0x005e5fc8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CNOTEWND_H
#define CNOTEWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWnd;
class EQ_Note;
class CNoteWnd : public CSidlScreenWnd {   // vtable 0x005e5fc8
public:
    CNoteWnd(int* parent);
    bool CheckNote(EQ_Note*);                                                 // 0x0042953d
    void SetNote(const char*);                                                // 0x0042956e
    void Activate();                                                          // 0x004294f4 (ordinary member; not a base virtual)
    virtual int HandleKeyboardMsg(unsigned int, unsigned int, bool);          // 0x00429691 (override of CXWnd::HandleKeyboardMsg; vtable slot 26)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00429660 (override of CSidlScreenWnd::WndNotification)
    virtual void Deactivate();                                                // 0x00419e3c (vtable slot 34: eqgame's shared Deactivate, folded)

    unsigned char Activated;          // +0x134  our local name isActive; 3 reads, 2 writes: CNoteWnd, Activate
    char          Unknown135[0x3];    // +0x135  no access found
    CXWnd*        Note;               // +0x138  GetChildItem("Note")
    CXStr         NoteStr;            // +0x13C  our local name noteStr; CNoteWnd::Activate passes it to SetSTMLText
    CXWnd*        DoneButton;         // +0x140  GetChildItem("DoneButton")
    char          NoteBuffer[0x400];  // +0x144  our local noteBuffer[1024]
    char*         CurrentNote;        // +0x544  our local name currentNote: the note CheckNote 0x0042953d last opened, held as its Name (at the note's +0x000); the ctor 0x004293b6 clears it; CheckNote sets it, or clears it when that note comes again

};                                                                // 0x548 bytes

#define g_pNoteWnd             g_0x0063d5e4   // 0x0063d5e4  new CNoteWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CNoteWnd* g_0x0063d5e4;   // g_pNoteWnd

#endif // CNOTEWND_H
