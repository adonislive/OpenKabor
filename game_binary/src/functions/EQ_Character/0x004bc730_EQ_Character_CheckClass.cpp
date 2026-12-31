extern unsigned char g_0x0060551c[];  // a table
// 0x004bc730 EQ_Character_CheckClass - real C++
// Note: DoesFileExist((const char*)(DoesFileExist)) must return char, not int

extern "C" {
}
#include "EQ_Character.h"
#include "EQMisc.h"   // DoesFileExist 0x004f2aa1
// 0x004bc730
char EQ_Character::CheckClass(short raceIndex, short classIndex)
{
    if (raceIndex == RACE_ERUDITE - 1) {
        if (classIndex == CLASS_SHADOWKNIGHT - 1 || classIndex == CLASS_NECROMANCER - 1) {
            if (!DoesFileExist((const char*)((int)"paineel.s3d")))   // 0x006066d4
                return 0;
        }
    } else if (raceIndex == RACE_IKSAR - 1) {
        raceIndex = 12;
    } else if (raceIndex == RACE_VAH_SHIR - 1) {
        raceIndex = 13;
    }
    return ((unsigned char *)g_0x0060551c)[(int)raceIndex * 15 + (int)classIndex];
}
