#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
extern int g_0x007b9644; // best guess: CastingRelated_Particle__
// 0x0050b27c EQPlayer_TriggerSpellEffect
// A __fastcall free function (self in ECX, EDX unused) standing for the member TriggerSpellEffect of Mac, PPC and MMOBUGS
// (EQClasses.h:5720): as that member the build read 0 of 4: the new member in EQPlayer.h
// renumbers MainThread 0x005589d1's pinned scope table and grows CDisplay::MovePlayer 0x00504765 by 8 bytes.
#pragma optimize("y", off)

extern "C" void * __cdecl memcpy(void *, const void *, unsigned int);
#pragma intrinsic(memcpy)

#include "EQGfx_Dx8.h"   // t3dFloatFastCosine, t3dFloatFastSine

extern "C" bool __cdecl IsValidSpellIndex(int spellIndex);   // 0x004d79ea
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
int DoSpellEffect(int effectType, EQ_Spell* spell, EQPlayer* targetEntity, EQPlayer* casterEntity, int positionData, struct EQMissile* missile, unsigned long duration);   // definer's C++ declaration; 0x0052ca8d


#include "CDisplay.h"

#include "Packets.h"   // Action_Struct, message 0x4046's record (was HIT_tse here: srcId / entityId / amount / spellIndex)



static __inline void GetSpawnById(unsigned short id, EQPlayer **out)
{
    if (id <= 0 || id >= 5000)
        *out = 0;
    else
        *out = g_EntityArray[(unsigned int)id];
}

void __fastcall EQPlayer_TriggerSpellEffect(EQPlayer *self, int edxDummy, Action_Struct *hitData)   // 0x0050b27c
{
    EQPlayer *targetEntity;
    float *targetPosition = 0;
    float targetPos[3];
    EQPlayer *resolvedHit;
    EQ_Spell *spell;

    int spellIndex = hitData->spell;
    if (!IsValidSpellIndex(spellIndex)) {   // 0x004d79ea
        EQTRACE((int)"Bad spell # (%d) in TriggerSpellEffect()!\n", spellIndex);   // 0x00402314; 0x0061026c
        return;
    }

    if (spellIndex < 0 || spellIndex >= 4000)
        spell = g_pSpellManager->DefaultSpell;
    else
        spell = g_pSpellManager->Spells[spellIndex];

    if (spell == 0)
        return;
    if ((char)spell->TargetType == 0)
        return;

    GetSpawnById(hitData->source, &targetEntity);
    GetSpawnById(hitData->target, &resolvedHit);

    if (targetEntity != 0 && spell->SpellUsesDragonBreathEffect() == 0) {
        g_0x007b9644 = 1;
        if ((char)targetEntity->Class != CLASS_BARD || hitData->base_damage > 10) {
            ((g_pDisplay)->*(void (CDisplay::*)(void*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(targetEntity, spell->CastingAnim, 1, 0, 1.0f, 1);   // 0x004d933a (overload selected, then re-typed: definer ..., float speedMul, float blendTime)
        }
        g_0x007b9644 = 0;
    }

    switch (spell->Attrib[0]) {
    case 0x47:
        targetPosition = targetPos;
        if (resolvedHit != 0) {
            targetPos[0] = resolvedHit->Y;
            targetPos[1] = resolvedHit->X;
            targetPos[2] = resolvedHit->Z;
            break;
        }
        targetPos[0] = t3dFloatFastCosine(self->Heading) * spell->Range + self->Y;   // 0x007f9990
        targetPos[1] = t3dFloatFastSine(self->Heading) * spell->Range + self->X;   // 0x007f9994
        targetPos[2] = self->Z;
        break;
    case 0x21:
    case 0x6a:
    case 0x6c:
        targetPosition = targetPos;
        targetPos[0] = t3dFloatFastCosine(self->Heading) * spell->Range + self->Y;   // 0x007f9990
        targetPos[1] = t3dFloatFastSine(self->Heading) * spell->Range + self->X;   // 0x007f9994
        targetPos[2] = self->Z;
        break;
    }
    DoSpellEffect(2, spell, targetEntity, self, (int)(targetPosition), 0, 0);   // 0x0052ca8d
}
#pragma optimize("", on)
