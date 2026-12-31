// EQ_Main13.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046b1ae calls the EQ_Overlay ctor); vtable 0x005e78b8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN13_H
#define EQ_MAIN13_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main13 : public EQ_Overlay {   // vtable 0x005e78b8
public:
    EQ_Main13();                    // 0x0046b1ae
    virtual ~EQ_Main13();           // 0x0046b264 (scalar deleting dtor 0x0046b248; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain13 g_0x007f9540   // 0x007f9540  the EQ_Main13 overlay (CEverQuest::InitOverlays news it); declared EQ_Main13* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main13* g_0x007f9540;   // g_pMain13

#endif // EQ_MAIN13_H
