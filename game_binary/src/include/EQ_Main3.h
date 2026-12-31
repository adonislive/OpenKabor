// EQ_Main3.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046bd72 calls the EQ_Overlay ctor); vtable 0x005e7918.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN3_H
#define EQ_MAIN3_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main3 : public EQ_Overlay {   // vtable 0x005e7918
public:
    EQ_Main3();                     // 0x0046bd72
    virtual ~EQ_Main3();            // 0x0046be28 (scalar deleting dtor 0x0046be0c; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain3 g_0x007f956c   // 0x007f956c  the EQ_Main3 overlay (CEverQuest::InitOverlays news it); declared EQ_Main3* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main3* g_0x007f956c;   // g_pMain3

#endif // EQ_MAIN3_H
