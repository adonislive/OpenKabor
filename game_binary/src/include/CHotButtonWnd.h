// CHotButtonWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0041f8ed calls the CSidlScreenWnd ctor); vtable 0x005e5678.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CHOTBUTTONWND_H
#define CHOTBUTTONWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CLabel;
class CXWnd;
class CInvSlotWnd;
class CSpellGemWnd;
class CHotButtonWnd : public CSidlScreenWnd {   // vtable 0x005e5678
public:
    CHotButtonWnd(int* parent);
    void Init();                                                    // 0x0041fab4 (MMOBUGS's list's name; ours: Activate_Timer. Not a base virtual)
    void UpdatePage();                                               // 0x00420969 (Mac's, PPC's and MMOBUGS's list's name; ours: Activate_HotkeyPage)
    void DoHotButton(short buttonIndex, int isLeftClick);                     // 0x004209bd
    void DoHotButtonRightClick(short);                                        // 0x00420cc6
    void Activate();                                                          // 0x0041fac6 (ordinary member; not a base virtual)
    virtual int Draw();                                                       // 0x00413b14 (vtable slot 3: eqgame's shared return-0 Draw, folded)
    virtual void Deactivate();                                                // 0x00419e3c (vtable slot 34: eqgame's shared Deactivate, folded)
    virtual int OnProcessFrame();                                             // 0x0041fae9 (override of CXWnd::OnProcessFrame)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00420462 (override of CSidlScreenWnd::WndNotification)

    unsigned char Activated;         // +0x134  our local name IsActive; 3 reads, 2 writes: CHotButtonWnd, Activate
    char          Unknown135[0x3];   // +0x135  no access found
    CButtonWnd*   PageLeftButton;    // +0x138  GetChildItem("HB_PageLeftButton"), xml Button
    CButtonWnd*   PageRightButton;   // +0x13C  GetChildItem("HB_PageRightButton"), xml Button
    CLabel*       CurrentPageLabel;  // +0x140  GetChildItem("HB_CurrentPageLabel"), xml Label
    int           PageIndex;         // +0x144  our local name pageIndex; the ctor 0x0041f8ed and UpdatePage 0x00420969 set it
    CButtonWnd*   Button[10];        // +0x148  GetChildItem("HB_Button%d")
    CInvSlotWnd*  InvSlot[10];       // +0x170  GetChildItem("HB_InvSlot%d")
    CSpellGemWnd* SpellGem[10];      // +0x198  GetChildItem("HB_SpellGem%d")
    int           Timer;             // +0x1C0  our local name timer; Init 0x0041fab4 sets it, OnProcessFrame 0x0041fae9 reads it
};

#define g_pHotButtonWnd        g_0x0063d628   // 0x0063d628  new CHotButtonWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CHotButtonWnd* g_0x0063d628;   // g_pHotButtonWnd

// One hot button: what kind of button it is and which thing it holds (the hot-button windows switch on Type and use Id
// as the inventory slot, spell gem, social, ability ... that the type names).
struct HotButtonSlot {   // 4 bytes
    unsigned char Type;     // +0  0 empty; CHotButtonWnd::WndNotification stores 1 .. 8 by what is dropped on the button
    char          Unknown1; // +1  (ours: no access found; alignment before Id)
    short         Id;       // +2  -1 empty
};
// The hot-button bank at 0x007F6862 (EQMisc.h's g_HotButtonSlots): 10 pages of 10 slots, then the hot button on the cursor
// and the page shown. The code reads the page through the bank (WndNotification), so those three are its members too.
// Here and not in EQMisc.h: a type there changes CEverQuest::CEverQuest's code (1 byte shorter, measured).
struct HotButtonBank {   // 0x195 bytes
    HotButtonSlot Slots[100];   // +0x000  [page * 10 + button]
    char          CursorType;   // +0x190  = g_CursorHotButtonType (EQMisc.h)
    char          Unknown191;   // +0x191  (ours: no access found; alignment before CursorIndex)
    short         CursorIndex;  // +0x192  = g_CursorHotButtonIndex (EQMisc.h)
    signed char   Page;         // +0x194  = g_HotkeyPage (EQMisc.h)
};
#define g_HotButtonBank (*(HotButtonBank*)((char*)((unsigned char*)&g_0x007f67f8 + 0x6a)))   // 0x007F6862  the bank

#endif // CHOTBUTTONWND_H
