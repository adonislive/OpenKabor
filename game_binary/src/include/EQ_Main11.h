// EQ_Main11.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046b02c calls the EQ_Overlay ctor); vtable 0x005e7898.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN11_H
#define EQ_MAIN11_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main11 : public EQ_Overlay {   // vtable 0x005e7898
public:
    EQ_Main11();                    // 0x0046b02c
    virtual ~EQ_Main11();           // 0x0046b0e2 (scalar deleting dtor 0x0046b0c6; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain11 g_0x007f9548   // 0x007f9548  the EQ_Main11 overlay (CEverQuest::InitOverlays news it); declared EQ_Main11* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main11* g_0x007f9548;   // g_pMain11

#endif // EQ_MAIN11_H
