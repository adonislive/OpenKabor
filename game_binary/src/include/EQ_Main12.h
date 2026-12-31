// EQ_Main12.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046b0ed calls the EQ_Overlay ctor); vtable 0x005e78a8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN12_H
#define EQ_MAIN12_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main12 : public EQ_Overlay {   // vtable 0x005e78a8
public:
    EQ_Main12();                    // 0x0046b0ed
    virtual ~EQ_Main12();           // 0x0046b1a3 (scalar deleting dtor 0x0046b187; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain12 g_0x007f9544   // 0x007f9544  the EQ_Main12 overlay (CEverQuest::InitOverlays news it); declared EQ_Main12* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main12* g_0x007f9544;   // g_pMain12

#endif // EQ_MAIN12_H
