// EQ_Main15.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046aba2 calls the EQ_Overlay ctor); vtable 0x005e7838.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN15_H
#define EQ_MAIN15_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main15 : public EQ_Overlay {   // vtable 0x005e7838
public:
    EQ_Main15();                    // 0x0046aba2
    virtual ~EQ_Main15();           // 0x0046ac58 (scalar deleting dtor 0x0046ac3c; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain15 g_0x007f9538   // 0x007f9538  the EQ_Main15 overlay (CEverQuest::InitOverlays news it); declared EQ_Main15* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main15* g_0x007f9538;   // g_pMain15

#endif // EQ_MAIN15_H
