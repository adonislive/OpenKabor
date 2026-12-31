// CInvSlot.h -- shared class header.
// No base found (the ctor 0x00421b3e calls no known class ctor); `new 0x14`; vtable 0x005e59e0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CINVSLOT_H
#define CINVSLOT_H

#include "CXStr.h"
#include "CXRect.h"
#include "CXPoint.h"

class CInvSlotWnd;
class CTextureAnimation;
class EQ_Item;
class CInvSlot {   // vtable 0x005e59e0
public:
    CInvSlot();                                       // 0x00421b3e
    virtual ~CInvSlot();                              // 0x00421b6f (scalar deleting dtor 0x00421b53; vtable slot 0)
    void SetInvSlotWnd(void*);                                                // 0x00421b94
    void SetItem(void*);                                                      // 0x00421c22
    void SliderComplete(int);                                                 // 0x00421d1e
    void HandleLButtonDown(CXPoint pt);                                       // 0x004d0c0e: empty, the same copy (Mac, MMOBUGS EQClasses.h:2448); on purpose no body:
                                                                              //   a body in 0x004d0c0e's file, even alone, built 0 of 4 (measured: the link kept
                                                                              //   CSpellGemTemplate 0x0057f440's copy of the 0x00570af0 fold group, CXStr::Empty 0x00570af0);
                                                                              //   CInvSlotWnd::HandleLButtonDown 0x005a7bc0's call goes to EQ_PC::CheckSkillImprove 0x004d0c0e by name (dedefine.txt
                                                                              //   rename), as ~CRaid 0x0043777e's does
    void HandleLButtonUp(CXPoint pt, char hotButtonSlot);                            // 0x00421e48
    void HandleLButtonHeld(int, int);                                         // 0x00422353
    void HandleLButtonUpAfterHeld(CXPoint pt);                                // 0x004d0c0e: empty in this build (eqgame's one shared copy, ret 8); CInvSlotWnd::HandleLButtonUpAfterHeld calls it (Mac)
    void HandleRButtonDown(CXPoint pt);                                       // 0x004d0c0e: empty, the same copy; CInvSlotWnd::HandleRButtonDown calls it (Mac)
    void DoDrinkEatPoison(EQ_Item* item, int slot);                           // 0x004223ca (this is not read)
    void HandleRButtonUp(int, int);                                           // 0x00422804
    void HandleRButtonHeld(int, int);                                         // 0x00422987 (Mac's, PPC's, MMOBUGS's list's and Zeal's name; ours: DisplayItemIfValid)
    void HandleRButtonUpAfterHeld(int, int);                                  // 0x004229cf (Mac's, PPC's and MMOBUGS's list's name; ours: CheckItemDisplayWindowAndActivat): CInvSlotWnd::HandleRButtonUpAfterHeld 0x005a7fc0 calls it on its CInvSlot; it deactivates the item display window

    CInvSlotWnd*       InvSlotWnd;        // +0x04  Zeal invSlotWnd; SetInvSlotWnd; the dtor clears the window's SubTexture through it
    CTextureAnimation* TextureAnimation;  // +0x08  Zeal; SetInvSlotWnd makes it from "A_DragItem" and gives it to the window as SubTexture
    int                Index;             // +0x0C  Zeal: the index in CInvSlotMgr's slots; the ctor and dtor set -1
    EQ_Item*           Item;              // +0x10  Zeal; SetItem; the bank / give / trade PostDraw tooltips need it
};                                                                // 0x14 bytes

#endif // CINVSLOT_H
