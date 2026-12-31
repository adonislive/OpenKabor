// CSocialEditWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00432c80 calls the CSidlScreenWnd ctor); `new 0x1b4`; vtable 0x005e6c40.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSOCIALEDITWND_H
#define CSOCIALEDITWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CEditWnd;
class CSocialEditWnd : public CSidlScreenWnd {   // vtable 0x005e6c40
public:
    CSocialEditWnd(int* parent);
    void Init();                                                              // 0x00432e0a (MMOBUGS's list's name; ours: Activate2)
    void ClickedAccept();                                                     // 0x00432efc (Mac's, PPC's and MMOBUGS's list's name; ours: SaveSocialCommandData)
    void ClickedClear();                                                      // 0x00433044 (Mac's and MMOBUGS's list's name; ours: ClearSocialEditFields)
    void ClickedTextColorButton(int);                                         // 0x004330a4 (MMOBUGS's list's name; ours: UpdateSelectedSocialHotkey)
    unsigned int GetSocialTextColor(int);                                     // 0x004330d3
    void UpdateControlsFromSocial();                                          // 0x004330f6
    void Activate(int);                                                       // 0x00432e1f (ordinary member; not a base virtual)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00432e9d (override of CSidlScreenWnd::WndNotification)
    virtual int Draw();                                                       // 0x00413b14 (vtable slot 3: eqgame's shared return-0 Draw, folded)
    virtual void Deactivate();                                                // 0x00419e3c (slot 34: folded with CExploreModeWnd::Deactivate)
    virtual int OnSetFocus(CXWnd*);                                           // 0x00432e61 (override of CXWnd::OnSetFocus, slot 41)
    virtual int OnProcessFrame();                                             // 0x00416d99 (slot 43: the CXWnd::OnProcessFrame tail jump, folded)

    unsigned char Activated;        // +0x134  set by Activate, cleared by Deactivate; the selector buttons and Escape read it. Zeal Activated
    char          Unknown135[0x3];  // +0x135  no access found
    int           SocialPage;       // +0x138  our local name socialPage; Init 0x00432e0a zeroes it; Activate 0x00432e1f sets it (the social's index / 12); ClickedAccept 0x00432efc and UpdateControlsFromSocial 0x004330f6 read it
    int           SocialLine;       // +0x13C  our local name socialLine; Init 0x00432e0a zeroes it; Activate 0x00432e1f sets it (the social's index % 12); ClickedAccept 0x00432efc and UpdateControlsFromSocial 0x004330f6 read it
    int           SelectedIndex;    // +0x140  our local name selectedIndex: the text colour index; Init 0x00432e0a zeroes it; ClickedTextColorButton 0x004330a4 and UpdateControlsFromSocial 0x004330f6 set it; ClickedAccept 0x00432efc stores it as the social's colour
    CButtonWnd*   AcceptButton;     // +0x144  GetChildItem("SEW_Accept_Button"), xml Button
    CButtonWnd*   ClearButton;      // +0x148  GetChildItem("SEW_Clear_Button"), xml Button
    CButtonWnd*   TCButton[20];     // +0x14C  GetChildItem("SEW_TC%dButton"), xml Button
    CEditWnd*     NameInput;        // +0x19C  GetChildItem("SEW_NameInput"), xml Editbox
    CEditWnd*     LineInput[5];     // +0x1A0  GetChildItem("SEW_Line%dInput"), xml Editbox

};                                                                // 0x1B4 bytes

#define g_pSocialEditWnd       g_0x0063d684   // 0x0063d684  new CSocialEditWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CSocialEditWnd* g_0x0063d684;   // g_pSocialEditWnd

#endif // CSOCIALEDITWND_H
