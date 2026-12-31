// EQ_Main5.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046b4b2 calls the EQ_Overlay ctor); vtable 0x005e78f8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN5_H
#define EQ_MAIN5_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main5 : public EQ_Overlay {   // vtable 0x005e78f8
public:
    EQ_Main5();                     // 0x0046b4b2
    virtual ~EQ_Main5();            // 0x0046b568 (scalar deleting dtor 0x0046b54c; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain5 g_0x007f9564   // 0x007f9564  the EQ_Main5 overlay (CEverQuest::InitOverlays news it); declared EQ_Main5* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main5* g_0x007f9564;   // g_pMain5

#endif // EQ_MAIN5_H
