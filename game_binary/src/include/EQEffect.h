// EQEffect.h -- shared class header.
// No base found (the ctor 0x004db9a9 calls no known class ctor); `new 0x80`.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). The data members (after the Remaining
// objects item's check 4): the constructor 0x004db9a9's layout; the first 0x30 bytes are the PhysicsBlock layout
// (EQMissile.h) that process_physics moves, with its names; the rest are named from the constructor's parameters and
// what ProcessEffects / process_physics do with them. The constructor, destructor and ProcessEffects still define
// their own struct EQEffect (C2011). Not declared yet: ctors / dtors, overrides of base virtuals.
#ifndef EQEFFECT_H
#define EQEFFECT_H

#include "CXStr.h"
#include "CXRect.h"

class EQEffect {
public:

    float Y;                     // +0x00  position[0], or the Y of the player / missile it follows (ProcessEffects); CreateActor's first position
    float X;                     // +0x04
    float Z;                     // +0x08
    float Heading;               // +0x0C  ProcessEffects keeps the followed object's Heading here
    float ViewActorPitch;        // +0x10  CreateActor's pitch argument; t3dSetActorLocation's [4]
    float MovementSpeed;         // +0x14  type 2: the effect's size; ProcessEffects zeroes it in the last 200 ms
    float MovementSpeedY;        // +0x18
    float MovementSpeedX;        // +0x1C
    float MovementSpeedZ;        // +0x20
    float MovementSpeedHeading;  // +0x24  type 2: headingOffset
    float MovementSpeedPitch;    // +0x28  type 2: pitchOffset
    float Pitch;                 // +0x2C  ProcessEffects keeps the followed object's Pitch here
    char  Name[0x20];            // +0x30  the actor definition name ("%s_ACTORDEF" of the effect name)
    EQEffect* prev;              // +0x50  the effect list (g_pEffectList)
    EQEffect* next;              // +0x54
    int   parentId;              // +0x58  the constructor's parentId: the EQPlayer* the effect follows (ProcessEffects)
    int   sourceId;              // +0x5C  the constructor's sourceId: the EQMissile* the effect follows (ProcessEffects)
    int   actor;                 // +0x60  CDisplay::CreateActor's result; the destructor deletes it
    int   light;                 // +0x64  type 1: CDisplay::CreateLight's result; the destructor deletes it
    float baseSize;              // +0x68  the constructor's baseSize; ProcessEffects' distance from the followed object
    float RotationSpeed;         // +0x6C  ProcessEffects adds it to the actor's location [5] (CreateActor's rotationSpeed slot) each update; the constructor's parameter is named tintIntensity
    unsigned int EndTime;        // +0x70  the time it ends (creation time + 750 ms for type 1, + 2000 for type 2 with a player); ProcessEffects deletes it once GameTimeMs passes it; 0 = no end
    unsigned int PhysicsTimer;   // +0x74  process_physics' name; the constructor stores EqGetTime(), ProcessEffects runs process_physics once 0x21 ms have passed
    short headingOffset;         // +0x78  the constructor's headingOffset; ProcessEffects adds it to the followed Heading
    short pitchOffset;           // +0x7A  the constructor's pitchOffset; ProcessEffects adds it to the followed Pitch
    short Type;                  // +0x7C  process_physics' name; the constructor's effectType (ProcessEffects switches on it); 2 alignment bytes follow
};                                                                // 0x80 bytes

// EQEffect's data (defined once in EQEffect_data.cpp; data_names.txt points at the line below so the name map knows its address):
extern "C" char g_stream[56];   // 0x006f0748  _g_stream  the zlib z_stream DecompressBuffer 0x004dbc8c inflates through (56 B = sizeof(z_stream))

#define g_pEffectList           g_0x007f94b4   // 0x007f94b4  the head of the effect list; EQEffect::EQEffect pushes each new effect here, ~EQEffect unlinks it (as g_pMissileList)

#endif // EQEFFECT_H
