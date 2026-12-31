// CQuantityWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0042f1a0 calls the CSidlScreenWnd ctor); `new 0x150`; vtable 0x005e6620.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CQUANTITYWND_H
#define CQUANTITYWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CEditWnd;
class CSliderWnd;
class CXWnd;
class CQuantityWnd : public CSidlScreenWnd {   // vtable 0x005e6620
public:
    CQuantityWnd(int* parent);
    void CheckMaxEditWnd();                                                   // 0x0042f48c
    void UpdateEditWndFromSlider();                                           // 0x0042f54f
    void UpdateSliderFromEditWnd();                                           // 0x0042f5d0
    void Accept();                                                            // 0x0042f65a (MMOBUGS's list's commented-out name, private; ours: GetValue)
    void Activate(CXWnd*, int, int, int, int, bool);                             // 0x0042f28a (ordinary member; not a base virtual)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0042f41d (override of CSidlScreenWnd::WndNotification)
    virtual int Draw();                                                       // 0x00413b14 (vtable slot 3: eqgame's shared return-0 Draw, folded)
    virtual void Deactivate();                                                // 0x00419e3c (vtable slot 34: eqgame's shared Deactivate, folded)
    virtual int OnProcessFrame();                                             // 0x00416d99 (vtable slot 43: eqgame's shared CXWnd::OnProcessFrame tail, folded)

    unsigned char Activated;        // +0x134  Zeal
    char          Unknown135[0x3];  // +0x135  no access found
    int           Quantity;         // +0x138  Activate; CSliderWnd::GetValue path
    int           MaxQuantity;      // +0x13C  Activate parameter; 0 closes the window
    CXWnd*        CallerWnd;        // +0x140  Activate parameter; compared with windows when the value is sent
    CSliderWnd*   Slider;           // +0x144  GetChildItem("QTYW_Slider"), xml Slider
    CEditWnd*     SliderInput;      // +0x148  GetChildItem("QTYW_SliderInput"), xml Editbox
    CButtonWnd*   AcceptButton;     // +0x14C  GetChildItem("QTYW_Accept_Button"), xml Button

};                                                                // 0x150 bytes

#define g_pQuantityWnd         g_0x0063d658   // 0x0063d658  new CQuantityWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CQuantityWnd* g_0x0063d658;   // g_pQuantityWnd

#endif // CQUANTITYWND_H
