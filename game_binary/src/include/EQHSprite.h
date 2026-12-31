// EQHSprite.h -- shared class header.
// No ctor found in its folder.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
// Fields: the layout InitAnimationTracks 0x004d8cab reads, its local struct SpriteInst until
// then (Mac and PPC type that argument EQHSprite*). The first 0x28 bytes stay a pad, as SpriteInst had them.
#ifndef EQHSPRITE_H
#define EQHSPRITE_H

#include "CXStr.h"
#include "CXRect.h"

class EQHSprite {
public:
    char  pad00[0x28];
    int   spriteDef;          // +0x28
    short dagCount;           // +0x2C
    short pad2e;              // +0x2E
    int   trackArray[0x4f];   // +0x30 .. +0x16C
    int   slots[0x91];        // +0x16C .. +0x3B0
    char  flag;               // +0x3B0
    int get_object(char*);                                                    // 0x004eec80 (Mac's and PPC's name and char*; ours was findActorInfoByName, const char*)
};

#endif // EQHSPRITE_H
