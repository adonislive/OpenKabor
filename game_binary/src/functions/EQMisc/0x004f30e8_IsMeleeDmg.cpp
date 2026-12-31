
#include "Packets.h"   // Action_Struct
// 0x004f30e8 IsMeleeDmg
// Mac (__Z10IsMeleeDmgP17_EQMissileHitinfo) and PPC (IsMeleeDmg__FP17_EQMissileHitinfo) name it as our code does; the label
// said isDamageTypeFromMelee.
extern "C" int __cdecl IsMeleeDmg(Action_Struct* packet)   // 0x004f30e8
{
    switch (packet->type) {
        case 0: case 1: case 2: case 3:
        case 8: case 10:
        case 21: case 23: case 26:
        case 28: case 30:
        case 36: case 37: case 38:
        case 51: case 52:
            return 1;
        default:
            return 0;
    }
}
