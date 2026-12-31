// EQSwitch.h -- shared class header.
// A door, or anything else in a zone that moves, triggers or teleports (doors, lifts, spinners, traps, pressure plates,
// particle sources). No base, no vtable; 0x90 bytes (the zone's _switches.dat records are 0x90-byte images of it). The
// switches form a list whose head is g_pSwitchList (Mac EQSwitch::top). Fields from our code.
#ifndef EQSWITCH_H
#define EQSWITCH_H

#include "CXStr.h"
#include "CXRect.h"

// The server's switch record, 0x2C bytes (packets 0x4095 and 0x41F7; Mac _EQClientSwitch). The ctor's parameter type keeps
// the name DoorTable: it is in the ctor's link name.
struct DoorTable {
    char Name[0x10];                    // +0x00
    float Y;                            // +0x10
    float X;                            // +0x14
    float Z;                            // +0x18
    float Heading;                      // +0x1C
    short Pitch;                        // +0x20
    short Scale;                        // +0x22  percent
    char Unknown24[2];                  // +0x24  unknown: no code reads or writes it
    unsigned char SwitchId;             // +0x26
    char SwitchType;                    // +0x27
    char State;                         // +0x28
    char DefaultState;                  // +0x29
    short Param;                        // +0x2A
};                                      // 0x2C bytes

class EQPlayer;   // the member below takes EQPlayer*
struct T3D_tagACTORINSTANCE;   // get_switch 0x005214b6's actor (CDisplay.h)
class EQSwitch {
public:
    void ChangeState(unsigned char, EQPlayer*, bool);                         // 0x00521815 sets State, plays the sound
    void RepopSwitch();                                                       // 0x005215cd back toward DefaultState
    float TopSpeed(float*);                                                   // 0x0052160f a spinner's top speed (and its acceleration)
    unsigned int RepopFrequency();                                            // 0x0052169e ms before it returns to DefaultState
    float GetCustomMoveDistance();                                            // 0x0052230e the distance Param gives
    EQSwitch(EQSwitch*, EQPlayer*, DoorTable*, char*, int);                   // 0x00520f91 the ctor: from a file record, the server's DoorTable, or a spawn
    ~EQSwitch();                                                              // 0x00521434 unlinks it and deletes its actor
    EQSwitch* get_switch(T3D_tagACTORINSTANCE*);                              // 0x005214b6 the switch whose Actor this is (Mac get_switch)
    EQSwitch* get_switch_with_id(int, int);                                   // 0x005214d5 the switch with that SwitchId; the second argument is not read (Mac get_switch_with_id)
    void InitializeSwitchColors();                                            // 0x005214f2
    unsigned char GetNextUnusedSwitchId();                                    // 0x0052151d
    void ResetSwitchState(unsigned char);                                     // 0x00521590
    int GetSwitchDamage();                                                    // 0x005217ba
    unsigned char SwitchWasOpened(short, short, EQPlayer*, bool*);                  // 0x00521c77
    unsigned char SwitchIsNotUsable(short);                                   // 0x00521d6f
    void UseSwitch(unsigned short, short, short);                             // 0x00521d91
    void LoadSwitchSounds(int);                                               // 0x00522072

    char ObjectType;                    // +0x00  always 5 (CollsnCallbackForFloor 0x004b36ba tests it through the actor's user data); +0x01..+0x03 no access
    EQSwitch* Prev;                     // +0x04  the list (the ctor pushes the switch on g_pSwitchList; the dtor unlinks it)
    EQSwitch* Next;                     // +0x08
    unsigned char SwitchId;             // +0x0C  get_switch_with_id compares it; packets 0x408D / 0x408E carry it
    char Name[15];                      // +0x0D  the actor name (%s_ACTORDEF)
    unsigned char SwitchType;           // +0x1C  picks the motion, sound, close time and damage
    unsigned char State;                // +0x1D  0 closed, 1 open, 2 opening, 3 closing, 4 trap fired; +0x1E..+0x1F no access
    float DefaultY;                     // +0x20  the closed position; motion starts or ends here
    float DefaultX;                     // +0x24
    float DefaultZ;                     // +0x28
    float DefaultHeading;               // +0x2C
    float DefaultPitch;                 // +0x30  also type 0x35's hours (0, 1, 2) and type 0x39's hide flag (1)
    float Y;                            // +0x34  the position now (CreateActor and the actor updates take it)
    float X;                            // +0x38
    float Z;                            // +0x3C
    float Heading;                      // +0x40
    float Pitch;                        // +0x44
    unsigned char DefaultState;         // +0x48  the State it returns to
    char Clickable;                     // +0x49  clear: a player can't use it directly (combination switches)
    char HasCombo;                      // +0x4A  UseSwitch takes the combination path
    char IsTemplate;                    // +0x4B  the ctor's last argument (every caller passes 0): set, it skips the actor and takes the other id counter; the name rests on Mac's s_iTemplateId
    unsigned char LockDifficulty;       // +0x4C  compared with the pick / disarm skill
    char LinkedCombo[5];                // +0x4D  the place to flip on each linked switch; 0xFF by default
    char Combo[5];                      // +0x52
    char ComboTarget[5];                // +0x57  solved when Combo equals it in all 5 places
    char Unknown5C;                     // +0x5C  unknown: the ctor copies it and InitializeSwitchColors clears it; nothing reads it; +0x5D no access
    short KeyItemId;                    // +0x5E  the key's item id; -1 none
    short Scale;                        // +0x60  percent; 100 by default
    short Param;                        // +0x62  meaning depends on SwitchType (a close time, a distance, an effect, a zone id); -2 / -3 never close by itself
    unsigned char LinkedIds[5];         // +0x64  the switches UseSwitch passes the use on to; 0xFF none
    char Unknown69[23];                 // +0x69  unknown: a string the ctor copies from a file record (or stores empty); nothing reads it
    int Actor;                          // +0x80  CreateActor's result (a T3D actor); for type 0x35 an effect handle
    int LastChangeTime;                 // +0x84  EqGetTime when the state last changed
    float SpinSpeed;                    // +0x88  spinners speed up to their top speed
    char Unknown8C[4];                  // +0x8C  unknown: no access; only the 0x90 size (file records, new) shows it
};                                      // 0x90 bytes

#define g_pSwitchList g_0x007f94b8     // 0x007f94b8  the switch list's head (Mac EQSwitch::top); the ctor pushes on it
#define g_pLastTrapSwitch g_0x007912a0 // 0x007912a0  the last trap switch that hit the player (TouchingSwitch's cooldown); a C++ global: EQSwitch* g_0x007912a0

#define g_NextSwitchId          g_0x007912a4   // 0x007912a4  EQSwitch::GetNextUnusedSwitchId 0x0052151d takes the first free id from here and steps it

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQSwitch* g_0x007f94b8;   // g_pSwitchList
extern "C" EQSwitch* g_0x007912a0;   // g_pLastTrapSwitch

#endif // EQSWITCH_H
