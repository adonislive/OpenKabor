// EQ_CreateBS.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0044b587 calls the EQ_Overlay ctor); vtable 0x005e76f8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_CREATEBS_H
#define EQ_CREATEBS_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_CreateBS : public EQ_Overlay {   // vtable 0x005e76f8
public:
    EQ_CreateBS();                  // 0x0044b587 (Mac: EQ_CreateBS::EQ_CreateBS())
    virtual ~EQ_CreateBS();         // 0x0044b65d (scalar deleting dtor 0x0044b641; vtable slot 3 -- slots 0-2 are EQ_Overlay's; slot 4 0x0044b668 not declared virtual yet, #45.5)
    virtual void DefineImages();                                                      // 0x0044b668 (the class's own virtual, vtable slot 4 +0x10; Mac's and PPC's name; ours: RegisterOverlayElementsForCharacterCreation)

    char  Unknown080[0x4];          // +0x80 unknown: no access found in our code (the class is 0x84 bytes: DoCharacterCreation's new 0x84)
};

#define g_pCreateBS g_0x007f95a4   // 0x007f95a4  the character creation backdrop overlay EQ_CreateBS (CEverQuest::DoCharacterCreation news it); declared EQ_CreateBS* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_CreateBS* g_0x007f95a4;   // g_pCreateBS

#endif // EQ_CREATEBS_H
