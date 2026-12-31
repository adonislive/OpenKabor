// EQ_CreateBS6.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0044ba45 calls the EQ_Overlay ctor); vtable 0x005e774c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_CREATEBS6_H
#define EQ_CREATEBS6_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_CreateBS6 : public EQ_Overlay {   // vtable 0x005e774c
public:
    EQ_CreateBS6();                 // 0x0044ba45
    virtual ~EQ_CreateBS6();        // 0x0044baef (scalar deleting dtor 0x0044bad3; vtable slot 3 -- slots 0-2 are EQ_Overlay's)

    char  Unknown080[0x4];          // +0x80 unknown: no access found in our code (the class is 0x84 bytes: DoCharacterCreation's new 0x84)
};

#define g_pCreateBS6 g_0x007f95b8   // 0x007f95b8  the character creation backdrop overlay EQ_CreateBS6 (CEverQuest::DoCharacterCreation news it); declared EQ_CreateBS6* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_CreateBS6* g_0x007f95b8;   // g_pCreateBS6

#endif // EQ_CREATEBS6_H
