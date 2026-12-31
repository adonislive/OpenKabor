// CInvSlotWnd.h -- shared class header.
// Base CXWnd (the ctor 0x005a75e0 calls the CXWnd ctor); `new 0x12c`; vtable 0x005eb774.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CINVSLOTWND_H
#define CINVSLOTWND_H

#include "CXWnd.h"
#include "CXStr.h"
#include "CXRect.h"
class CTextureAnimation;   // the ctor's 4th parameter (Mac)
class CInvSlot;
class CParamScreenPiece;   // SetAttributesFromSidl's parameter
class CInvSlotWnd : public CXWnd {   // vtable 0x005eb774
public:
    CInvSlotWnd(CXWnd*, unsigned int, CXRect, CTextureAnimation*, int, int, int);   // 0x005a75e0 (Mac's CInvSlotWnd::CInvSlotWnd parameters)
#ifdef LINK_STEERING_CInvSlotWnd   // link-steering only: defined by its producer file alone, so no other file sees this line
    explicit CInvSlotWnd(int);   // link-steering only, defined in 0x005a75e0_CInvSlotWnd_CInvSlotWnd.cpp
#endif
    void SetInvSlot(CInvSlot* slot);                                          // 0x005a7780 (Mac, MMOBUGS's type)
    virtual int Draw();                                                       // 0x005a7790 (override of CXWnd::Draw)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x005a7aa0 (override of CXWnd::WndNotification)
    virtual void SetAttributesFromSidl(CParamScreenPiece*);                                // 0x005a7ad0 (override of CXWnd::SetAttributesFromSidl)
    virtual int HandleLButtonUp(int, int, unsigned int);                      // 0x005a7b10 (override of CXWnd::HandleLButtonUp)
    virtual int HandleLButtonDown(int, int, unsigned int);                    // 0x005a7bc0 (override of CXWnd::HandleLButtonDown)
    virtual int HandleLButtonHeld(int, int, unsigned int);                    // 0x005a7c80 (override of CXWnd::HandleLButtonHeld)
    virtual int HandleLButtonUpAfterHeld(int, int, unsigned int);             // 0x005a7d10 (override of CXWnd::HandleLButtonUpAfterHeld)
    virtual int HandleRButtonDown(int, int, unsigned int);                    // 0x005a7dc0 (override of CXWnd::HandleRButtonDown)
    virtual int HandleRButtonUp(int, int, unsigned int);                      // 0x005a7e80 (override of CXWnd::HandleRButtonUp)
    virtual int HandleRButtonHeld(int, int, unsigned int);                    // 0x005a7f30 (override of CXWnd::HandleRButtonHeld)
    virtual int HandleRButtonUpAfterHeld(int, int, unsigned int);             // 0x005a7fc0 (override of CXWnd::HandleRButtonUpAfterHeld)

    virtual ~CInvSlotWnd();                                                   // 0x005a7700

    CTextureAnimation* Background;       // +0x0FC  ctor parameter; CreateXWndFromTemplate passes CInvSlotTemplate +0x6C, FindAnimation of the XML Background
    int                EQType;           // +0x100  ctor slotId; Zeal SlotID; SIDL InvSlot EQType
    int                ItemOffsetX;      // +0x104  ctor parameter; CreateXWndFromTemplate passes CInvSlotTemplate +0x74, the XML ItemOffsetX
    int                ItemOffsetY;      // +0x108  ctor parameter; CreateXWndFromTemplate passes CInvSlotTemplate +0x78, the XML ItemOffsetY
    CTextureAnimation* SubTexture;       // +0x10C  our local subTex in Draw
    int                Quantity;         // +0x110  Draw prints it when > 0
    unsigned char      Selected;         // +0x114  CInvSlotMgr::SelectSlot sets and clears it through CInvSlot +4; ctor 0; Draw paints a 0xFFFFFF00 rectangle over the slot while set
    unsigned char      HotButtonSlot;    // +0x115  ctor 0; CHotButtonWnd's ctor sets 1 on its HB_InvSlot windows. While set, HandleLButtonHeld / HandleLButtonUpAfterHeld
                                         //         pick nothing up and the dtor leaves the CInvSlot attached; HandleLButtonUp passes it to CInvSlot::HandleLButtonUp,
                                         //         which then lets a hot-button cursor (AttachType 4..10) drop here (Zeal: that call's third argument)
    char               Unknown116[0x2];  // +0x116  no access found
    CInvSlot*          InvSlot;          // +0x118  Zeal invSlot; ctor stores the CInvSlot
    void*              Font;             // +0x11C  Draw uses it as a CTextureFont
    int                Active;           // +0x120  Zeal
    unsigned long      HoverTint;        // +0x124  ctor -1; Draw uses it for Background while the mouse is over the slot
    unsigned long      Tint;             // +0x128  ctor 0xFFC0C0C0; Draw uses it for Background otherwise
};                                                                // 0x12C bytes

#endif // CINVSLOTWND_H
