// EQMissile.h -- shared class header.
// One thing in flight: an arrow, a thrown weapon or a spell. EQPlayer::DoAttack news one, HandleWorldMessage news one
// from another client's packet 0x4045; they sit on a doubly linked list (head g_0x007f94a4) that RealRender_World moves
// every frame. No base, no vtable; 0x70 bytes. The ctor sends the whole object as the packet
// (send_message(.., 0x4045, this, 0x70, 1)), so the layout is a wire format: no new fields, no reordering.
// Fields from our code; the 12 floats at +0x0C are EQPlayer +0x48's, under EQPlayer's names.
// `struct`: the ctor's link name spells its EQMissile* parameter as a struct (PAU0@).
#ifndef EQMISSILE_H
#define EQMISSILE_H

#include "CXStr.h"
#include "CXRect.h"

class EQ_Equipment; class EQPMInfo; class EQPlayer; struct T3D_tagACTORINSTANCE;

struct EQMissile {
    EQMissile(EQ_Equipment* equip, EQPlayer* player, EQMissile* src,   // 0x00502540 the ctor; src: rebuild from a
              char* name, unsigned char weaponType, unsigned short targetId);   // received packet (not sent again)
    ~EQMissile();                       // 0x00502dfa (Mac name; file label EQMissile__EQMissile): unlinks it, clears
                                        // g_0x007f94e4 if it is that one, ends a spell's effects, deletes ActorInfo.
                                        // Callers call it, then ::operator delete
    void HitActor(T3D_tagACTORINSTANCE* actorInstance, unsigned char flag);   // 0x00503057 (file label; Mac name): for a launched spell
                                        // with affect 0x4C, prints the sentinel message for the player that actor is
    void ProcessMissile();              // 0x0050315e (file label; Mac name): once MissileAnimationEndTime has passed,
                                        // places it (on the target for some spells), creates its actor and light
    void MissileAI();                   // 0x00503582 (file label; Mac name): steers Heading / Pitch toward
                                        // ActorInfo->Following, and hits it when within 2
    EQMissile* is_missile_actor(T3D_tagACTORINSTANCE* actorInstance);   // 0x00503039 (file label; Mac name): the missile whose actor
                                        // instance this is, or 0; walks the list from g_0x007f94a4 (CollsnCallbackForMissile
                                        // calls it on that head; this is not read)
    void CleanUpMyEffects();            // 0x00502ff7 (MMOBUGS name): deletes the
                                        // effects whose missile this is (EQEffect +0x5C), or only unhooks them for spell 0x35B

    char           Unknown00;           // +0x00  unknown: the ctor stores 1, nothing reads it and the copy branch skips it
    EQMissile*     Prev;                // +0x04  the ctor links it at the head of the list; ~EQMissile unlinks it
    EQMissile*     Next;                // +0x08  every walk of the list
    float          Y;                   // +0x0C  the launcher's Y (EQPlayer +0x48 and on: the same 12 floats)
    float          X;                   // +0x10
    float          Z;                   // +0x14  the launcher's Z plus half its model height
    float          Heading;             // +0x18  the launcher's Heading, or AimAtTarget's; MissileAI turns it
    float          ViewActorPitch;      // +0x1C  the launcher's Pitch; plus 128 for a thrown weapon
    float          MovementSpeed;       // +0x20  the ctor's thrust: 1.0 not launched, 1.5 a spell (0.8 spell 0x35B), 4.0 thrown, 2.5 other,
                                        //        0.0 for a spell placed on its target; process_physics adds it along Heading / Pitch
    float          MovementSpeedY;      // +0x24  the launcher's; added to Y
    float          MovementSpeedX;      // +0x28  added to X
    float          MovementSpeedZ;      // +0x2C  added to Z
    float          MovementSpeedHeading;// +0x30  ctor 0.0; process_physics adds it to Heading
    float          MovementSpeedPitch;  // +0x34  ctor 0.0, or -20.0 for a launched non-thrown item; added to ViewActorPitch
    float          Pitch;               // +0x38  the launcher's Pitch, or AimAtTarget's; MissileAI turns it
    EQPMInfo*      ActorInfo;           // +0x3C  the ctor news it from ActorDef; ~EQMissile deletes it
    unsigned short ShooterId;           // +0x40  the launcher's SpawnId; looked up for EQPMInfo::MissileShooter
    unsigned short TargetId;            // +0x42  the ctor's targetId argument (a spawn id); looked up for EQPMInfo::Following
    short          ItemId;              // +0x44  EQ_Item::ID, with the top bit set when the item's Magic bit 0 is
    unsigned short Offense;             // +0x46  EQ_Character::offense(SkillUsed), or Level for a spell
    int            DamageOrSpellId;     // +0x48  EQ_Item::Damage (plus ammo); EQ_Item::SpellIdEx when ItemSkill is 9
    unsigned char  Light;               // +0x4C  EQ_Item::Light
    unsigned char  Weight;              // +0x4D  EQ_Item::Weight
    unsigned char  Range;               // +0x4E  EQ_Item::Range (plus ammo); 0: not launched, not sent
    unsigned char  ItemSkill;           // +0x4F  EQ_Item::Skill, or 7; 9: a spell
    unsigned char  SkillUsed;           // +0x50  EQPlayer::SkillUsed(ItemSkill), or EQ_Item::AttackDelay for skill 0x16
    char           ActorDef[0x1F];      // +0x51  the name, or EQ_Item::IDFile; EQPMInfo's actor definition; the rest of the 0x70
};                                      // 0x70 bytes

// The missile globals. Aliases, so the link names stay g_0x...; the globals are declared once at the end of this header.
#define g_pMissileList          g_0x007f94a4   // 0x007f94a4  the head of the missile list; the ctor pushes each new missile here, walks go through ->Next (our code: pinstEQMissile)
#define g_pControlledMissile    g_0x007f94e4   // 0x007f94e4  the missile the debug window title follows: MoveMissile prints its position when it is this one, MovePlayer prints the player's only while it is 0; every store is 0 (our code: ControlledMissile)

// On purpose, a view: the 12-float block process_physics integrates. A player's starts at EQPlayer::Y (+0x48), a
// missile's at EQMissile::Y (+0x0C), an effect's at its Pos, so one walk serves all three; the names are EQPlayer's,
// +0x48 to +0x77. process_physics and ProcessEffects fill one pointer from several types. CDisplay::MoveMissile fills it
// from a missile only and keeps the block's address in its own register: read as the missile's flat fields instead,
// MoveMissile's size changed (0 of 4, measured).
struct PhysicsBlock {
    float Y, X, Z, Heading, ViewActorPitch, MovementSpeed;
    float MovementSpeedY, MovementSpeedX, MovementSpeedZ, MovementSpeedHeading, MovementSpeedPitch, Pitch;
};

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQMissile* g_0x007f94a4;   // g_pMissileList
extern "C" EQMissile* g_0x007f94e4;   // g_pControlledMissile

#endif // EQMISSILE_H
