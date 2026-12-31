// EQ_Main4.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0046b573 calls the EQ_Overlay ctor); `new 0x80`; vtable 0x005e7908.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_MAIN4_H
#define EQ_MAIN4_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Main4 : public EQ_Overlay {   // vtable 0x005e7908
public:
    EQ_Main4();                     // 0x0046b573
    virtual ~EQ_Main4();            // 0x0046b6a1 (scalar deleting dtor 0x0046b685; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
    void DefineImages();   // 0x0046b6ac the images for the player's class (the ctor calls it); Mac's and PPC's name; ours: registerOverlayElementsByCharacterClass

};                                                                // 0x80 bytes

#define g_pMain4 g_0x007f9568   // 0x007f9568  the EQ_Main4 overlay (CEverQuest::InitOverlays news it); declared EQ_Main4* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main4* g_0x007f9568;   // g_pMain4

#endif // EQ_MAIN4_H
