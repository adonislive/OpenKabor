// EQ_Main10.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046af6b calls the EQ_Overlay ctor); vtable 0x005e7888.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN10_H
#define EQ_MAIN10_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main10 : public EQ_Overlay {   // vtable 0x005e7888
public:
    EQ_Main10();                    // 0x0046af6b
    virtual ~EQ_Main10();           // 0x0046b021 (scalar deleting dtor 0x0046b005; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain10 g_0x007f954c   // 0x007f954c  the EQ_Main10 overlay (CEverQuest::InitOverlays news it); declared EQ_Main10* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main10* g_0x007f954c;   // g_pMain10

#endif // EQ_MAIN10_H
