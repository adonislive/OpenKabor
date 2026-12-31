// CColorPickerWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00414ceb calls the CSidlScreenWnd ctor); `new 0x1ac`; vtable 0x005e45e0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCOLORPICKERWND_H
#define CCOLORPICKERWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CEditWnd;
class CSliderWnd;
class CXWnd;
class CColorPickerWnd : public CSidlScreenWnd {   // vtable 0x005e45e0
public:
    CColorPickerWnd(int* parent);
    void SetCurrentcolor(unsigned int);                                       // 0x00414f87
    void CheckMaxEditWnd();                                                   // 0x0041506c (MMOBUGS's list's name; ours: UpdateSlidersFromEditBoxes)
    void UpdateCurrentColor();                                                // 0x00415032 (MMOBUGS's list's name; ours: UpdateColorPreviewFromRGB)
    void UpdateEditWndFromSlider(CSliderWnd*, CEditWnd*, int*);               // 0x00415447 (CSliderWnd*, CEditWnd*: Mac and MMOBUGS's list; ours was void*, void*)
    void UpdateSliderFromEditWnd(CSliderWnd*, CEditWnd*, int*);               // 0x00415488 (Mac's and MMOBUGS's list's name and types; ours: UpdateSliderFromEditBox, void*, void*)
    void Activate(int, int);                                                  // 0x00414f2a (ordinary member; not a base virtual)
    virtual void Deactivate();                                                // 0x00414f6a (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00415241 (override of CSidlScreenWnd::WndNotification; vtable +0x84)

    unsigned char Activated;         // +0x134  set by Activate, cleared by Deactivate; the selector buttons and Escape read it. Zeal Activated
    char          Unknown135[0x7];   // +0x135  no access found
    int           MaxValue;          // +0x13C  our local name maxValue; 3 reads, 1 writes: CheckMaxEditWnd 0x0041506c, CColorPickerWnd 0x00414ceb
    CXWnd*        CallerWnd;         // +0x140  Activate parameter callerWindowPtr
    CButtonWnd*   TCButton[16];      // +0x144  GetChildItem("CPW_TC%dButton"), xml Button
    int           RedValue;          // +0x184  our local name red_value; 2 reads, 2 writes: CColorPickerWnd_WndNotification 0x00415241, CColorPickerWnd_SetCurrentcolor 0x00414f87
    CSliderWnd*   RedSlider;         // +0x188  GetChildItem("CPW_RedSlider"), xml Slider
    CEditWnd*     RedSliderInput;    // +0x18C  GetChildItem("CPW_RedSliderInput"), xml Editbox
    int           GreenValue;        // +0x190  our local name green_value; 3 reads, 2 writes: CColorPickerWnd_WndNotification 0x00415241, CColorPickerWnd_SetCurrentcolor 0x00414f87
    CSliderWnd*   GreenSlider;       // +0x194  GetChildItem("CPW_GreenSlider"), xml Slider
    CEditWnd*     GreenSliderInput;  // +0x198  GetChildItem("CPW_GreenSliderInput"), xml Editbox
    int           BlueValue;         // +0x19C  our local name blue_value; 3 reads, 2 writes: CColorPickerWnd_WndNotification 0x00415241, CColorPickerWnd_SetCurrentcolor 0x00414f87
    CSliderWnd*   BlueSlider;        // +0x1A0  GetChildItem("CPW_BlueSlider"), xml Slider
    CEditWnd*     BlueSliderInput;   // +0x1A4  GetChildItem("CPW_BlueSliderInput"), xml Editbox
    CButtonWnd*   AcceptButton;      // +0x1A8  GetChildItem("CPW_Accept_Button"), xml Button

};                                                                // 0x1AC bytes

#define g_pColorPickerWnd      g_0x0063d62c   // 0x0063d62c  new CColorPickerWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CColorPickerWnd* g_0x0063d62c;   // g_pColorPickerWnd

#endif // CCOLORPICKERWND_H
