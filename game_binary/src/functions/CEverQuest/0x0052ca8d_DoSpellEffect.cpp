#include "EQ_Spell.h"
extern int g_0x007912ac;
// 0x0052ca8d DoSpellEffect

extern "C" float g_0x007f6f6c;
extern "C" float g_0x007f6f70;

#include "EQPlayer.h"
#include "EQMisc.h"   // g_ShowSpellEffects


struct Vec3;
int __cdecl DoParticleEffectNew(int spellId, int effectType, SpellParticleRecord* effectData, EQPlayer* sourceEntity, EQPlayer* targetEntity, Vec3* position, struct EQMissile* missile, unsigned long effectFlags, bool skipExistingEffects);   // definer's C++ declaration; 0x0052c64a
struct EQEffect* DoSpriteEffect(int index, SpellEffectRecord* base, EQPlayer* target, EQPlayer* caster, float* p4, struct EQMissile* missile);   // definer's C++ declaration; 0x0052b73f
int __cdecl DoParticleEffect(int effectType, SpellEffectRecord* effectData, EQPlayer* sourceEntity, EQPlayer* targetEntity, struct EQEffect* effect, float* customPositionPtr, int actorPtr, unsigned long effectDuration);   // definer's C++ declaration; 0x0052bee2

int DoSpellEffect(int effectType, EQ_Spell* spell, EQPlayer* targetEntity, EQPlayer* casterEntity, int positionData, struct EQMissile* missile, unsigned long duration)   // 0x0052ca8d
{
    struct EQEffect* spriteEffect = 0;
    if (targetEntity == 0) return 0;
    if (spell == 0) return 0;
    if (spell->OldParticleEffect == 0 && spell->NewParticleEffect == 0) return 0;
    if (effectType < 0 || effectType > 2) return 0;

    int soundId;
    if (spell->NewParticleEffect != 0)
        soundId = spell->NewParticleEffect->blocks[effectType].soundId;
    else
        soundId = spell->OldParticleEffect->sub[effectType].soundRef;

    if (effectType != 1 && soundId != -1) {
        int ent = (int)targetEntity;
        if (effectType == 2)
            ent = (int)casterEntity;
        if (ent != 0)
            ((EQPlayer*)(ent))->PlaySoundA(soundId); // 0x0050c23e
    }

    if (spell->NewParticleEffect != 0) {
        if (g_SpellParticleDensity > 0.0f && g_SpellParticleOpacity > 0.0f) {   // 0x007f6f6c; 0x007f6f70; 0x005e6f4c
            int spellId = spell->ID;
            g_0x007912ac = DoParticleEffectNew(spellId, effectType, spell->NewParticleEffect, targetEntity, casterEntity, (Vec3*)(positionData), missile, duration, 0);   // 0x0052c64a
        }
    } else {
        if (g_ShowSpellEffects != 0 || effectType == 1 || spell->SpellUsesDragonBreathEffect() == 1) {
            if (spell->OldParticleEffect->sub[effectType].effectMode != -1) {
                spriteEffect = DoSpriteEffect(effectType, spell->OldParticleEffect, targetEntity, casterEntity, (float*)(positionData), missile);   // 0x0052b73f
            }
            DoParticleEffect(effectType, spell->OldParticleEffect, targetEntity, casterEntity, spriteEffect, (float*)(positionData), (int)missile, duration);   // 0x0052bee2
        }
    }
    return 1;
}
