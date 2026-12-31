// CGiveWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0041eb3e calls the CSidlScreenWnd ctor); `new 0x164`; vtable 0x005e536c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CGIVEWND_H
#define CGIVEWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CInvSlotWnd;
class CLabel;
class CGiveWnd : public CSidlScreenWnd {   // vtable 0x005e536c
public:
    CGiveWnd(int* parent);
    void UpdateGiveDisplay();                                           // 0x0041edde (Mac's, PPC's and MMOBUGS's list's name; ours: UpdateGiveWindowDisplay)
    void Activate();                                                          // 0x0041ec8e (ordinary member; not a base virtual)
    virtual void Deactivate();                                                // 0x0041ecb1 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0041ed71 (override of CSidlScreenWnd::WndNotification)
    virtual int PostDraw();                                                   // 0x0041ecd9 (override of CXWnd::PostDraw; vtable +0x10)
    virtual int OnProcessFrame();                                             // 0x00416d99 (override of CXWnd::OnProcessFrame, vtable +0xac; eqgame folds it with CConfirmationDialog::OnProcessFrame -- defined in that file)

    unsigned char Activated;        // +0x134  our local name m_bActive; 3 reads, 3 writes: CGiveWnd, Activate
    char          Unknown135[0x3];  // +0x135  no access found
    CButtonWnd*   MyMoney[4];       // +0x138  GetChildItem("GVW_MyMoney%d"), xml Button
    CButtonWnd*   GiveButton;       // +0x148  GetChildItem("GVW_Give_Button"), xml Button
    CButtonWnd*   CancelButton;     // +0x14C  GetChildItem("GVW_Cancel_Button"), xml Button
    CLabel*       NPCName;          // +0x150  GetChildItem("GVW_NPCName"), xml Label
    CInvSlotWnd*  MyItemSlot[4];    // +0x154  GetChildItem("GVW_MyItemSlot%d"), xml InvSlot

};                                                                // 0x164 bytes

#define g_pGiveWnd             g_0x0063d678   // 0x0063d678  new CGiveWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CGiveWnd* g_0x0063d678;   // g_pGiveWnd

#endif // CGIVEWND_H
