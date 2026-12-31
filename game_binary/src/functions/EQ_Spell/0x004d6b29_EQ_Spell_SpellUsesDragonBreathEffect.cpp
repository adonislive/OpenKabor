#include "EQ_Spell.h"
// 0x004d6b29 EQ_Spell_SpellUsesDragonBreathEffect
int EQ_Spell::SpellUsesDragonBreathEffect()
{
    if (OldParticleEffectIndex >= 0x3d && OldParticleEffectIndex <= 0x40)
        return 1;
    return 0;
}
