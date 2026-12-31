// 0x004c82dc EQ_Spell_IsStackableDot
// MMOBUGS's list (EQClasses.cpp:4288, bool EQ_Spell::IsStackableDot(void) const) names it; Mac's and PPC's strings have no name
// for it. Ours was ICanSpellStackMultipleTimes. It returns 0 for a spell exempt from DoT stacking, a beneficial one or one without
// duration, and 1 when one of its effects is 0 (the HP change): a damage-over-time spell that may stack. Its file is in
// functions/EQ_Character, inside EQ_Character's run.
#include "EQ_Spell.h"
bool EQ_Spell::IsStackableDot() const
{
    if (DotStackingExempt != 0)
        return 0;
    if (SpellType >= 1)
        return 0;
    if (DurationType == 0)
        return 0;
    for (int i = 0; i < 12; i++) {
        if (Attrib[i] == 0)
            return 1;
    }
    return 0;
}
