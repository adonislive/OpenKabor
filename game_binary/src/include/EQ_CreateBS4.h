// EQ_CreateBS4.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0044b8b1 calls the EQ_Overlay ctor); vtable 0x005e772c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_CREATEBS4_H
#define EQ_CREATEBS4_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_CreateBS4 : public EQ_Overlay {   // vtable 0x005e772c
public:
    EQ_CreateBS4();                 // 0x0044b8b1
    virtual ~EQ_CreateBS4();        // 0x0044b970 (scalar deleting dtor 0x0044b954; vtable slot 3 -- slots 0-2 are EQ_Overlay's)

    char  Unknown080[0x4];          // +0x80 unknown: no access found in our code (the class is 0x84 bytes: DoCharacterCreation's new 0x84)
};

#define g_pCreateBS4 g_0x007f95b0   // 0x007f95b0  the character creation backdrop overlay EQ_CreateBS4 (CEverQuest::DoCharacterCreation news it); declared EQ_CreateBS4* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_CreateBS4* g_0x007f95b0;   // g_pCreateBS4

#endif // EQ_CREATEBS4_H
