// EQ_ItemData.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0044fcce calls the EQ_Overlay ctor); `new 0xa4`; vtable 0x005e77b0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_ITEMDATA_H
#define EQ_ITEMDATA_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Item;

class EQ_ItemData : public EQ_Overlay {   // vtable 0x005e77b0
public:
    EQ_ItemData();                  // 0x0044fcce
    virtual ~EQ_ItemData();         // 0x0044fda9 (scalar deleting dtor 0x0044fd8d; vtable slot 3)
    virtual void Activate();                                                  // 0x0044fdb4 (override of EQ_Overlay::Activate, vtable slot 1)
    void draw();                                                              // 0x0044fe20
    virtual void Deactivate();                                                // 0x004528d6 (override of EQ_Overlay::Deactivate)

    char  Unknown080[0x10];         // +0x80 unknown: no access found in our code
    EQ_Item* Item;                  // +0x90 the item shown (draw reads its fields; Deactivate clears it)
    short ItemSlot;                 // +0x94 the spell shown instead, -1 for an item: a spell id, or id + 10000 (0x2710) to show only its name (draw)
    short InspectSlot;              // +0x96 while EQ_Main's inspect window is up, the slot whose name draw prints from EQ_Main; -1 = none
    char  Unknown098[0x4];          // +0x98 unknown: no access found in our code
    int   Unknown09C;               // +0x9C unknown: only 0 is stored (Activate, CEverQuest::RMouseUp, EQ_Main::Deactivate)
    char  RedrawWinOnClose;         // +0xA0 set when Activate marks EQ_Main's item-data window record for redraw (layout mode 2); Deactivate marks it again while set
    char  Unknown0A1[0x3];          // +0xA1 unknown: no access found in our code
};                                                                // 0xA4 bytes

#define g_pItemData g_0x007f94c4       // 0x007f94c4  the item / spell display window (CEverQuest::InitOverlays news it; the ProcessButton handlers fill Item / ItemSlot and Activate it); declared EQ_ItemData* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_ItemData* g_0x007f94c4;   // g_pItemData

#endif // EQ_ITEMDATA_H
