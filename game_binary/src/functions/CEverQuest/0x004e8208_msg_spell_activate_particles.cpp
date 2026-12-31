#include "EQ_Spell.h"
#include "Packets.h"   // particleMsg, messages 0x4266 / 0x4267
#include "SpellManager.h"
#include "EQPlayer.h"

// 0x004e8208 msg_spell_activate_particles (PPC's name for this handler, msg_spell_activate_particles(SpellActivateParticles*, int), two arguments as ours; ours was PlayParticleEffects. A test note here and the file named DoParticleEffectNew, the function it calls, 0x0052c64a)
// v3: Use positive condition for entityId to get JBE instead of JE

class EQPlayer;
struct Vec3;
int __cdecl DoParticleEffectNew(int spellId, int effectType, SpellParticleRecord* effectData, EQPlayer* sourceEntity, EQPlayer* targetEntity, Vec3* position, struct EQMissile* missile, unsigned long effectFlags, bool skipExistingEffects);   // definer's C++ declaration; 0x0052c64a

void __cdecl msg_spell_activate_particles(particleMsg* msg, int effectCount)   // 0x004e8208; messages 0x4266 / 0x4267: effectCount records
{
    int count = effectCount;
    if (count <= 0) return;

    short* currentEffect = &msg->spell;   // label: currentEffect walks the records' spell fields, one 4-byte particleMsg a step, with spawn_id the short before it, as the original steps it
    do {
        EQPlayer* entityPtr;
        unsigned short entityId = *(unsigned short*)((char*)currentEffect - 2);
        if (entityId > 0 && entityId < 5000) {
            entityPtr = g_EntityArray[entityId];
        } else {
            entityPtr = 0;
        }
        EQ_Spell* spellData;
        int spellId = *currentEffect;
        if (spellId < 0 || spellId >= 4000) {
            spellData = g_pSpellManager->DefaultSpell;
        } else {
            spellData = g_pSpellManager->Spells[spellId];
        }
        float positions[3];
        positions[0] = entityPtr->Y;
        positions[1] = entityPtr->X;
        positions[2] = entityPtr->Z;
        DoParticleEffectNew(spellId, 3, spellData->NewParticleEffect, entityPtr, entityPtr, (Vec3*)(positions), 0, 0, 1);   // 0x0052c64a
        currentEffect += 2;
        count--;
    } while (count != 0);
}
