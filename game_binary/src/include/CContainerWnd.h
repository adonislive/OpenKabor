// CContainerWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00416ae1 calls the CSidlScreenWnd ctor); `new 0x17c`; vtable 0x005e4920.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCONTAINERWND_H
#define CCONTAINERWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"
class EQ_Container;

class CButtonWnd;
class CLabel;
class CXWnd;
class CInvSlotWnd;
class CTextureAnimation;
class CContainerWnd : public CSidlScreenWnd {   // vtable 0x005e4920
public:
    virtual ~CContainerWnd();
    CContainerWnd(CXWnd* parent);
    void HandleCombine();                                                     // 0x00416e5b
    void SetContainer(EQ_Container*, int);                                              // 0x0041717d
    void CheckCloseable();                                                    // 0x0041766e
    bool ContainsNoDrop();                                                    // 0x004176b9 (MMOBUGS's list's name; ours: CheckCloseable2)
    void* ExpandRectangle(void*, int, int, int, int);   // 0x004176ec -- left on purpose here: a rect method (this is a rect: left / top / right / bottom at +0..+0xC; the union with the rect passed; both callers in SetContainer pass rects); declared in CXRect instead it changes CSidlScreenWnd::LoadIniInfo's register choice (measured)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00416d9e (override of CSidlScreenWnd::WndNotification)
    virtual int PostDraw();                                                   // 0x00416cfc (override of CXWnd::PostDraw; vtable +0x10)
    virtual void Deactivate();                                                // 0x00419e3c (override of CXWnd::Deactivate, vtable +0x88; eqgame folds it with CExploreModeWnd::Deactivate -- defined in that file)
    virtual int OnProcessFrame();                                             // 0x00416d99 (override of CXWnd::OnProcessFrame 0x00573490, vtable +0xac; the primary of 0x00416d99's file, which CConfirmationDialog::OnProcessFrame and the other tail-jump bodies fold onto)
    void Activate();                                                          // 0x0041f6d3 (ordinary member; not a base virtual)

    unsigned char Activated;          // +0x134  Activate sets it; the ctor clears it. Zeal says something, a DWORD
    char          Unknown135[0x3];    // +0x135  no access found
    EQ_Container* pContainerInfo;     // +0x138  the open bag (SetContainer stores it; WndNotification closes it). Zeal: Type, capacity, etc.
    CInvSlotWnd*  ContainerSlot[10];  // +0x13C  GetChildItem("ContainerSlot%d"); SetContainer gives each its EQType (a CInvSlotWnd field): the bag slot id, or -1
    CButtonWnd*   ContainerCombine;   // +0x164  GetChildItem("Container_Combine"), xml Button
    CXWnd*        DoneButton;         // +0x168  GetChildItem("DoneButton")
    CButtonWnd*   ContainerIcon;      // +0x16C  GetChildItem("Container_Icon"), xml Button
    CTextureAnimation* A_DragItem;    // +0x170  Zeal; the ctor copies "A_DragItem" into a new one and gives it to ContainerIcon as its decal; SetContainer sets the bag's icon cell
    CLabel*       ContainerLabel;     // +0x174  GetChildItem("Container_Label"), xml Label
    unsigned char CanCombine;         // +0x178  SetContainer: 1 for carried bags (22..29) and world containers (4000+), 0 for bank and trade; HandleCombine returns while 0
    unsigned char BorderOn;           // +0x179  CheckCloseable clears it with WindowStyle bit 8 (Zeal: border), sets it when the bit is put back
    char          Unknown17A[0x2];    // +0x17A  no access found

};                                                                // 0x17C bytes

#endif // CCONTAINERWND_H
