// 0x004bc677 EQ_Character_ClassMin
// Our binary names it: its three range messages below say "... out of range in ClassMin()!" (0x00606654, 0x00606680,
// 0x006066ac). MMOBUGS's list (EQClasses.cpp:4003, right after KunarkClass 0x004bc06a, as here), Mac
// (__ZN12EQ_Character8ClassMinEssh) and PPC (ClassMin__12EQ_CharacterFssUc) agree. Ours was BaseAttr, while BaseAttr 0x004bcdf1
// was ours ClassMin: the two names were swapped. It returns the class's entry for the attribute from the table 0x00605448,
// 15 classes per attribute (0 when an index is out of range).

extern "C" short g_0x00605448[];   // 0x00605448 the attribute table, shorts (EQ_Character_data.cpp)

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

#include "EQ_Character.h"

// 0x004bc677
unsigned char EQ_Character::ClassMin(short classIndex, short raceIndex, unsigned char attr)   // ignores this
{
    if (classIndex < 0 || classIndex > 14) {
        EQTRACE("cclass (%d) out of range in ClassMin()!\n", (int)classIndex);   // 0x00402314; 0x00606654
 // EQTRACE
        fdebug("cclass (%d) out of range in ClassMin()!\n", (int)classIndex);   // 0x00564b10; 0x00606654
 // fdebug
        return 0;
    }
    if (raceIndex < 0 || (raceIndex > 11 && raceIndex != RACE_IKSAR - 1 && raceIndex != RACE_VAH_SHIR - 1)) {
        EQTRACE("selRace (%d) out of range in ClassMin()!\n", (int)raceIndex);   // 0x00402314; 0x00606680
 // EQTRACE
        fdebug("selRace (%d) out of range in ClassMin()!\n", (int)raceIndex);   // 0x00564b10; 0x00606680
 // fdebug
        return 0;
    }
    if (attr > 6) {
        EQTRACE("attr (%d) out of range in ClassMin()!\n", attr);   // 0x00402314; 0x006066ac
 // EQTRACE
        fdebug("attr (%d) out of range in ClassMin()!\n", attr);   // 0x00564b10; 0x006066ac
 // fdebug
        return 0;
    }

    int raceBase = BaseAttr(raceIndex, attr);   // 0x004bcdf1 (the class's own member)
    int idx = (int)attr * 15 + (int)classIndex;
    short bv = g_0x00605448[idx];
    if (bv == 0) return 0;
    int sum = (int)bv + raceBase;
    if (sum <= raceBase) return 0;
    unsigned char res = sum - raceBase;
    return res;
}
