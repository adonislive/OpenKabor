
// 0x004d7a00 EQ_Spell_IsPermIllusionSpell
// MMOBUGS (EQClasses.cpp:4714), Mac (__ZNK8EQ_Spell19IsPermIllusionSpellEv) and PPC name it; ours was IsSpellWithShapeChangeEffect.
// Unless the spell is 0x11F or 0x259, it tests for the illusion effect 0x3A (SpellAffectIndex 0x004d79c8). Caller:
// EQ_Character::HandleSpecialPCAffects 0x004c62bd.
// thiscall, reads [this+0], compares to 0x11f and 0x259
// If match -> return 0. Else call SpellAffectIndex(0x3a) -> return != 0
// NEG AL / SBB EAX,EAX / NEG EAX = convert bool to int (0 or 1)
// =====================================================


#include "EQ_Spell.h"
int EQ_Spell::IsPermIllusionSpell() const   // 0x004d7a00 (a const method, as Mac, PPC and MMOBUGS declare it)
{
    if (ID != 0x11f && ID != 0x259)
        return SpellAffectIndex(0x3a) != 0; // 0x004d79c8
    return 0;
}
