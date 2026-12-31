// EQ_Main16.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046ac6f calls the EQ_Overlay ctor); vtable 0x005e7848.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN16_H
#define EQ_MAIN16_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main16 : public EQ_Overlay {   // vtable 0x005e7848
public:
    EQ_Main16();                    // 0x0046ac6f
    virtual ~EQ_Main16();           // 0x0046ad1d (scalar deleting dtor 0x0046ad01; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain16 g_0x007f9534   // 0x007f9534  the EQ_Main16 overlay (CEverQuest::InitOverlays news it); declared EQ_Main16* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main16* g_0x007f9534;   // g_pMain16

#endif // EQ_MAIN16_H
