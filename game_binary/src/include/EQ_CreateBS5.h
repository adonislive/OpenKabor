// EQ_CreateBS5.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0044b97b calls the EQ_Overlay ctor); vtable 0x005e773c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_CREATEBS5_H
#define EQ_CREATEBS5_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_CreateBS5 : public EQ_Overlay {   // vtable 0x005e773c
public:
    EQ_CreateBS5();                 // 0x0044b97b
    virtual ~EQ_CreateBS5();        // 0x0044ba3a (scalar deleting dtor 0x0044ba1e; vtable slot 3 -- slots 0-2 are EQ_Overlay's)

    char  Unknown080[0x4];          // +0x80 unknown: no access found in our code (the class is 0x84 bytes: DoCharacterCreation's new 0x84)
};

#define g_pCreateBS5 g_0x007f95b4   // 0x007f95b4  the character creation backdrop overlay EQ_CreateBS5 (CEverQuest::DoCharacterCreation news it); declared EQ_CreateBS5* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_CreateBS5* g_0x007f95b4;   // g_pCreateBS5

#endif // EQ_CREATEBS5_H
