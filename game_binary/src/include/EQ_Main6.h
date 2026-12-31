// EQ_Main6.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046b3f1 calls the EQ_Overlay ctor); vtable 0x005e78e8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN6_H
#define EQ_MAIN6_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main6 : public EQ_Overlay {   // vtable 0x005e78e8
public:
    EQ_Main6();                     // 0x0046b3f1
    virtual ~EQ_Main6();            // 0x0046b4a7 (scalar deleting dtor 0x0046b48b; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain6 g_0x007f9560   // 0x007f9560  the EQ_Main6 overlay (CEverQuest::InitOverlays news it); declared EQ_Main6* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main6* g_0x007f9560;   // g_pMain6

#endif // EQ_MAIN6_H
