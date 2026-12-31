#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
// 0x0040fa3a CCharacterSelect_SetLocationByClass
// , RET 12 (3 stack params), no EBP frame
// callee-saved: EBX (classId), ESI (entity)
// switch/jump table on (classId & 0xff), cases 1..15
// float member stores: nonzero -> MOV imm32, zero -> FLDZ/FSTP
// source case order: 1 2 3 5 4 6 7 8 9 10 11 12 13 14 15

extern "C" int g_0x00799660;   // FogBool

#include "CDisplay.h"


#include "CCharacterSelect.h"
void CCharacterSelect::SetLocationByClass(EQPlayer* entity, bool adjustForFloor, int classId)   // 0x0040fa3a (bool: Mac, PPC and MMOBUGS's list; ours was char)
{
    unsigned char cls = (unsigned char)classId;
    if (classId == -1)
        cls = entity->Class;
    entity->Heading = 0.0f;
    if (entity == g_pSelf) {
        g_0x00799660 = 0x3f99999a;
        g_pDisplay->SetDayPeriod(0x10); // 0x004b177f
        g_pDisplay->SetSunLight(); // 0x004b18b1
    }
    switch (cls) {
    case CLASS_WARRIOR:
        entity->Y = 600.0f;
        entity->X = 1475.0f;
        goto L_faca;
    case CLASS_CLERIC:
        entity->Y = 603.5f;
        entity->X = -328.0f;
        entity->Z = -85.0f;
        break;
    case CLASS_PALADIN:
        entity->Y = -847.0f;
        entity->X = -250.0f;
L_faca:
        entity->Z = -180.0f;
        break;
    case CLASS_SHADOWKNIGHT:
        entity->Y = 0.0f;
        entity->X = 680.0f;
        entity->Z = 135.0f;
        break;
    case CLASS_RANGER:
        entity->Y = -45.0f;
        entity->X = 1415.0f;
        entity->Z = 0.0f;
        break;
    case CLASS_DRUID:
        entity->Y = 60.0f;
        entity->X = -950.0f;
        entity->Z = 515.0f;
        if (entity != g_pSelf)
            break;
        g_0x00799660 = 0x400ccccd;
        goto L_fbd4;
    case CLASS_MONK:
        entity->X = -1120.0f;
        entity->Z = 385.0f;
        entity->Y = 0.0f;
        goto L_fbbf;
    case CLASS_BARD:
        entity->Y = 60.0f;
        entity->X = -230.0f;
        entity->Z = -870.0f;
        goto L_fbbf;
    case CLASS_ROGUE:
        entity->Y = -790.0f;
        entity->X = 640.0f;
        entity->Z = -20.0f;
        goto L_fbbf;
    case CLASS_SHAMAN:
        entity->Y = 2.0f;
        entity->X = 490.0f;
        entity->Z = -981.0f;
        break;
    case CLASS_NECROMANCER:
        entity->Y = -850.0f;
        entity->X = -1275.0f;
        entity->Z = -330.0f;
        goto L_fbbf;
    case CLASS_WIZARD:
        entity->Y = 600.0f;
        entity->X = 680.0f;
        entity->Z = -25.0f;
L_fbbf:
        if (entity == g_pSelf) {
            g_pDisplay->SetDayPeriod(0x17); // 0x004b177f
L_fbd4:
            g_pDisplay->SetSunLight(); // 0x004b18b1
        }
        break;
    case CLASS_MAGICIAN:
        entity->Y = -840.0f;
        entity->X = -1274.0f;
        entity->Z = -205.0f;
        break;
    case CLASS_ENCHANTER:
        entity->Y = -885.0f;
        entity->X = 685.0f;
        entity->Z = 160.0f;
        break;
    case CLASS_BEASTLORD:
        entity->Y = 0.0f;
        entity->X = -260.0f;
        entity->Z = -720.0f;
        break;
    }
    if (adjustForFloor)
        entity->PositionOnFloor(); // 0x0050c1a9
}
