// EQ_Main9.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046aeaa calls the EQ_Overlay ctor); vtable 0x005e7878.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN9_H
#define EQ_MAIN9_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main9 : public EQ_Overlay {   // vtable 0x005e7878
public:
    EQ_Main9();                     // 0x0046aeaa
    virtual ~EQ_Main9();            // 0x0046af60 (scalar deleting dtor 0x0046af44; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain9 g_0x007f9554   // 0x007f9554  the EQ_Main9 overlay (CEverQuest::InitOverlays news it); declared EQ_Main9* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main9* g_0x007f9554;   // g_pMain9

#endif // EQ_MAIN9_H
