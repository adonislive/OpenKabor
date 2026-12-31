// EQObject.h -- shared class header.
// No base found (the ctor 0x0050655e calls no known class ctor); `new 0x58`.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*); the data members are the constructor 0x0050655e's
// own layout (Remaining objects item, check 2; the names it uses, +0x40..0x50 from what it copies). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQOBJECT_H
#define EQOBJECT_H

#include "CXStr.h"
#include "CXRect.h"

struct T3D_tagACTORINSTANCE;
class EQObject {
public:
    int get_object(T3D_tagACTORINSTANCE*);                                                      // 0x005067e6

    unsigned char type;     // +0x00  7; 6 when nameB starts "LADDER", 8 when nameA starts "GRASS_"; the actor's user data (t3dSetActorUserData)
    char       pad_01[3];   // +0x01  alignment before prev; the constructor neither sets nor reads it (its own copy's name)
    EQObject*  prev;        // +0x04  the object list: EQObject::EQObject pushes the new object at its head (g_pObjectList)
    EQObject*  next;        // +0x08
    char       nameA[0x14]; // +0x0c
    char       nameB[0x1c]; // +0x20  the actor definition's base name ("%s_ACTORDEF")
    float      scale;       // +0x3c  SetActorScaleFactor's scale (1.0 when outside 0.1 .. 10)
    float      Y;           // +0x40  the constructor copies the player's Y; CDisplay::CreateActor takes it as its first position
                            //        (xPosition there: the engine's x is the game's Y, as for EQEffect)
    float      X;           // +0x44  ... its X
    float      Z;           // +0x48  ... its ActorInfo->FloorZ plus a constant
    float      Heading;     // +0x4c  ... its Heading
    float      Pitch;       // +0x50  ... its ViewActorPitch
    int        actor;       // +0x54  CDisplay::CreateActor's result; get_object finds an object by it
};                                                                // 0x58 bytes

#define g_pObjectList           g_0x007f94ac   // 0x007f94ac  the head of the object list; EQObject::EQObject pushes each new object here, ~EQObject unlinks it (as g_pMissileList)

#endif // EQOBJECT_H
