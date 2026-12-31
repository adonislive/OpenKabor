#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x004c3cef EQ_Character_CalculateDamageBonus
// __cdecl, 3 stack params (itemId unused)

int __cdecl EQ_Character_CalculateDamageBonus(EQ_PC* CharInfo, int itemId, int* damagePtr)   // 0x004c3cef
{
    int maxDamage;
    unsigned char value;
    unsigned char classId;

    if (CharInfo->SpawnInfo == 0)
        return 0;
    if ((char)CharInfo->SpawnInfo->Type != 0)
        return 0;

    value = CharInfo->Level;
    if (0x27 < value) {
        value = CharInfo->Class;
        if (value == CLASS_CLERIC || value == CLASS_DRUID || value == CLASS_SHAMAN)
            maxDamage = 0x50;
        else if (value <= 0xa || 0xe < value)
            maxDamage = 200;
        else
            maxDamage = 0x28;
        goto LAB_3dd9;
    }
    if (0x1d < value) {
        value = CharInfo->Class;
        if (value == CLASS_CLERIC || value == CLASS_DRUID || value == CLASS_SHAMAN)
            maxDamage = 0x1a;
        else if (value <= 0xa || 0xe < value)
            maxDamage = 0x3c;
        else
            maxDamage = 0x12;
        goto LAB_3dd9;
    }
    if (0x13 < value) {
        classId = CharInfo->Class;
        if (classId == CLASS_CLERIC || classId == CLASS_DRUID || classId == CLASS_SHAMAN)
            maxDamage = 0x14;
        else if (classId <= 0xa || 0xe < classId)
            maxDamage = 0x1e;
        else
            maxDamage = 0xc;
    }
    else if (9 < value) {
        classId = CharInfo->Class;
        if (classId == CLASS_CLERIC || classId == CLASS_DRUID || classId == CLASS_SHAMAN)
            maxDamage = 0xc;
        else if (classId <= 0xa || 0xe < classId)
            maxDamage = 0xe;
        else
            maxDamage = 10;
    }
    else {
        classId = CharInfo->Class;
        if (classId == CLASS_CLERIC || classId == CLASS_DRUID || classId == CLASS_SHAMAN)
            maxDamage = 9;
        else if (0xa < classId && classId <= 0xe)
            maxDamage = 6;
        else
            maxDamage = 10;
    }
LAB_3dd9:
    if (*damagePtr < 1)
        *damagePtr = 1;
    if (*damagePtr > maxDamage)
        *damagePtr = maxDamage;
    return 0;
}
