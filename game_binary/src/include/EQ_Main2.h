// EQ_Main2.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046be48 calls the EQ_Overlay ctor); vtable 0x005e7928.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN2_H
#define EQ_MAIN2_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main2 : public EQ_Overlay {   // vtable 0x005e7928
public:
    EQ_Main2();                     // 0x0046be48
    virtual ~EQ_Main2();            // 0x0046befe (scalar deleting dtor 0x0046bee2; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain2 g_0x007f9570   // 0x007f9570  the EQ_Main2 overlay (CEverQuest::InitOverlays news it); declared EQ_Main2* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main2* g_0x007f9570;   // g_pMain2

#endif // EQ_MAIN2_H
