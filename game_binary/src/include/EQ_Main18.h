// EQ_Main18.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046ade9 calls the EQ_Overlay ctor); vtable 0x005e7868.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN18_H
#define EQ_MAIN18_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main18 : public EQ_Overlay {   // vtable 0x005e7868
public:
    EQ_Main18();                    // 0x0046ade9
    virtual ~EQ_Main18();           // 0x0046ae9f (scalar deleting dtor 0x0046ae83; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain18 g_0x007f952c   // 0x007f952c  the EQ_Main18 overlay (CEverQuest::InitOverlays news it); declared EQ_Main18* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main18* g_0x007f952c;   // g_pMain18

#endif // EQ_MAIN18_H
