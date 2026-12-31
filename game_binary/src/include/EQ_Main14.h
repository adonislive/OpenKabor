// EQ_Main14.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046aae1 calls the EQ_Overlay ctor); vtable 0x005e7828.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN14_H
#define EQ_MAIN14_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main14 : public EQ_Overlay {   // vtable 0x005e7828
public:
    EQ_Main14();                    // 0x0046aae1
    virtual ~EQ_Main14();           // 0x0046ab97 (scalar deleting dtor 0x0046ab7b; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain14 g_0x007f953c   // 0x007f953c  the EQ_Main14 overlay (CEverQuest::InitOverlays news it); declared EQ_Main14* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main14* g_0x007f953c;   // g_pMain14

#endif // EQ_MAIN14_H
