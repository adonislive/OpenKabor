// EQ_Main17.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046ad28 calls the EQ_Overlay ctor); vtable 0x005e7858.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN17_H
#define EQ_MAIN17_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main17 : public EQ_Overlay {   // vtable 0x005e7858
public:
    EQ_Main17();                    // 0x0046ad28
    virtual ~EQ_Main17();           // 0x0046adde (scalar deleting dtor 0x0046adc2; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pMain17 g_0x007f9530   // 0x007f9530  the EQ_Main17 overlay (CEverQuest::InitOverlays news it); declared EQ_Main17* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main17* g_0x007f9530;   // g_pMain17

#endif // EQ_MAIN17_H
