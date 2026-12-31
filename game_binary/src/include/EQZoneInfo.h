// EQZoneInfo.h -- shared class header.
// No base found (the ctor 0x00523fed calls no known class ctor); `new 0x1a0`; vtable 0x005e8d70.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQZONEINFO_H
#define EQZONEINFO_H

#include "CXStr.h"
#include "CXRect.h"

enum EQZoneIndex {};   // a zone's index: DoesS3dZoneFileExist 0x004f2abd's parameter (Mac, PPC, MMOBUGS name the type; Mac's EQZoneInfo ctor (ours 0x00523fed), EQWorldData, CEverQuest and CDisplay zone methods take it too; no source names its values). Here, not EQMisc.h or EQWorldData.h (measured): there it changes CDisplay::MovePlayer 0x00504765 (+8 B) or CEverQuest::CEverQuest 0x005264cf (-1 B) and MainThread 0x005589d1's $T

class EQZoneInfo {   // vtable 0x005e8d70
public:
    EQZoneInfo(int expansion, int zoneId, const char* shortName, const char* longName, int nameStringId, unsigned long flags, int unknown198, int minLevel);   // 0x00523fed
    virtual ~EQZoneInfo();                            // 0x005240ab (scalar deleting dtor 0x0052408f; vtable slot 0)

    int Expansion;                                // +0x004  3 = Luclin (the only value our code tests)
    int ZoneId;                                   // +0x008
    char ShortName[0x81];                         // +0x00C
    char LongName[0x101];                         // +0x08D
    unsigned long Flags;                          // +0x190  bits: 0x2 newbie, 0x20 no bind, 0x4000 no air, 0x100000 MinLevel applies
    unsigned int NameStringId;                    // +0x194  string id of the zone's name
    int Unknown198;                               // +0x198  only the ctor touches it (0, 9, 10 or 13); no function reads it
    int MinLevel;                                 // +0x19C  applies when Flags has 0x100000
};                                                                // 0x1A0 bytes

#endif // EQZONEINFO_H
