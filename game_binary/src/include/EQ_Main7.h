// EQ_Main7.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046b330 calls the EQ_Overlay ctor); vtable 0x005e78d8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN7_H
#define EQ_MAIN7_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main7 : public EQ_Overlay {   // vtable 0x005e78d8
public:
    EQ_Main7();                     // 0x0046b330
    virtual ~EQ_Main7();            // 0x0046b3e6 (scalar deleting dtor 0x0046b3ca; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain7 g_0x007f955c   // 0x007f955c  the EQ_Main7 overlay (CEverQuest::InitOverlays news it); declared EQ_Main7* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main7* g_0x007f955c;   // g_pMain7

#endif // EQ_MAIN7_H
