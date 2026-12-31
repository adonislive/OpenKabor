// CBuffWindow.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00408d3a calls the CSidlScreenWnd ctor); vtable 0x005e3ea0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CBUFFWINDOW_H
#define CBUFFWINDOW_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWnd;
class CButtonWnd;
class CTextureAnimation;
class CBuffWindow : public CSidlScreenWnd {   // vtable 0x005e3ea0
public:
    void HandleSpellInfoDisplay(volatile int controlId);   // 0x00409072
    void MoveBuffWindowPosition(CXPoint pt);   // 0x00409733 -- left on purpose here: a rect method (this is a rect: left / top / right / bottom at +0..+0xC; its callers pass an icon rect and the compass strips' rects); MMOBUGS names it CXRect::Move, but a declaration in CXRect.h builds 0 of 4 (measured: CDisplay::MovePlayer 0x00504765 grows 8 bytes; MainThread 0x005589d1's $T5878 scope table is renamed)
    CBuffWindow(int* parent);
    void Init();                                                              // 0x00408f3e
    void RefreshIconArrangement();                                            // 0x004090e9
    void RefreshBuffDisplay();                                                // 0x00409334
    void SetBuffIcon(CButtonWnd*, int, int);                                  // 0x00409520
    void Activate();                                                          // 0x00408f83 (ordinary member; not a base virtual)
    virtual int OnProcessFrame();                                             // 0x00408f9f (override of CXWnd::OnProcessFrame)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00408ff1 (override of CSidlScreenWnd::WndNotification)
    virtual int PostDraw();                                                   // 0x004095fe (override of CXWnd::PostDraw)
    virtual void Deactivate();                                                // 0x00419e3c (override of CXWnd::Deactivate, vtable +0x88; eqgame folds it with CExploreModeWnd::Deactivate -- defined in that file)
    virtual CXSize* GetMinSize(CXSize* out) const;                            // 0x00409575 (override of CXWnd::GetMinSize 0x00573d50, vtable +0xdc; CXWnd.h's out-pointer form)

    virtual ~CBuffWindow();                                                   // 0x00408ede (deleting 0x00408ec2)

    unsigned char Activated;               // +0x134  our local name active; 2 reads, 2 writes: CBuffWindow, Activate
    unsigned char InitFlag;                // +0x135  our local name initFlag; 1 reads, 1 writes: Init, RefreshIconArrangement
    char          Unknown136[0x2];         // +0x136  no access found
    CTextureAnimation* BlueIconBackground;      // +0x138  Zeal; ctor FindAnimation("BlueIconBackground"); SetBuffIcon's background when the spell type is not 0
    CTextureAnimation* RedIconBackground;       // +0x13C  Zeal; ctor FindAnimation("RedIconBackground"); SetBuffIcon's background when the spell type is 0
    CTextureAnimation* CTextureAnimations[15];  // +0x140  Zeal; the ctor copies A_SpellIcons into each and gives it to Buff[i] as its decal; the dtor deletes them
    CButtonWnd*        Buff[15];                // +0x17C  GetChildItem("Buff%d"); SetBuffIcon sets their ButtonTemplate textures
    unsigned int  NextRefreshTime;         // +0x1B8  Zeal; OnProcessFrame compares the unsigned frame timer with it
    int           Width;                   // +0x1BC  Zeal
    int           Height;                  // +0x1C0  Zeal

};

#define g_pBuffWindow          g_0x0063d638   // 0x0063d638  new CBuffWindow

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CBuffWindow* g_0x0063d638;   // g_pBuffWindow

#endif // CBUFFWINDOW_H
