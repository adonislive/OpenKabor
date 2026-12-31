// 0x004cb4e8 EQ_Character_StopSpellCast2
// Left on purpose (measured): MMOBUGS's list (EQClasses.cpp:4321), Mac (__ZN12EQ_Character13StopSpellCastEh) and PPC
// (StopSpellCast__12EQ_CharacterFUc) call it StopSpellCast(unsigned char), an overload of StopSpellCast 0x004cb510. Declared
// under that name in EQ_Character.h it renumbers MainThread 0x005589d1's SEH scope table (link_facts/scope_tables.txt:3) and
// makes CDisplay::MovePlayer 0x00504765 8 bytes longer, and the build reads 0 of 4; so it keeps our name StopSpellCast2.
#include "EQ_Character.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
void EQ_Character::StopSpellCast2(int forceStop)
{
    EQPlayer* spawn = SpawnInfo;
    if (!spawn)
        return;
    EQPMInfo* ptr = spawn->ActorInfo;
    if (!ptr)
        return;
    short spellType = ptr->CastingSpellId;
    StopSpellCast(forceStop, spellType);
}
