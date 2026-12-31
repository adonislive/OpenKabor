// EQ_CreateBS2.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0044b732 calls the EQ_Overlay ctor); vtable 0x005e770c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_CREATEBS2_H
#define EQ_CREATEBS2_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_CreateBS2 : public EQ_Overlay {   // vtable 0x005e770c
public:
    EQ_CreateBS2();                 // 0x0044b732
    virtual ~EQ_CreateBS2();        // 0x0044b7dc (scalar deleting dtor 0x0044b7c0; vtable slot 3 -- slots 0-2 are EQ_Overlay's)

    char  Unknown080[0x4];          // +0x80 unknown: no access found in our code (the class is 0x84 bytes: DoCharacterCreation's new 0x84)
};

#define g_pCreateBS2 g_0x007f95a8   // 0x007f95a8  the character creation backdrop overlay EQ_CreateBS2 (CEverQuest::DoCharacterCreation news it); declared EQ_CreateBS2* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_CreateBS2* g_0x007f95a8;   // g_pCreateBS2

#endif // EQ_CREATEBS2_H
