#include "EQ_CharCreateS.h"
#include "EQ_PC.h"
// 0x004bb87b EQ_Character_ApplyFatigue
// MMOBUGS's list and PPC (ApplyFatigue__12EQ_CharacterFs) name it; ours was ApplyFatigueToStat, and its file and label had
// Sta 0x004bb127's name. It lowers a stat by the fatigue above Sta, at most 10. Callers: Str 0x004bafcb, Dex 0x004bb34e,
// Agi 0x004bb5d8.


#include "EQPlayer.h"

#pragma optimize("y", off)
unsigned short EQ_Character::ApplyFatigue(unsigned short baseStat)   // 0x004bb87b
{
    if (SpawnInfo == 0 || (char)SpawnInfo->Type != 0 || g_pCharCreateS != 0 || g_pCharInfo == 0)
        return baseStat;
    if ((short)(signed char)((EQ_PC*)this)->Fatigue < (short)((short)Sta()))
        return baseStat;
    unsigned char adj = (unsigned char)((EQ_PC*)this)->Fatigue - (unsigned char)((short)Sta());
    if (adj > 10)
        adj = 10;
    return (unsigned short)(unsigned char)((unsigned char)baseStat - adj);
}
#pragma optimize("", on)
