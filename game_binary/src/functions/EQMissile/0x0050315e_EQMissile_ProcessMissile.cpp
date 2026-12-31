#include "EQ_Spell.h"
#include "EQ_Character.h"   // the constants this file now names
#include "SpellManager.h"
#include "EQMissile.h"
#include "EQPlayer.h"
#include "CDisplay.h"
// 0x0050315e EQMissile::ProcessMissile
// The set_flag store is written inline at each of the 3 sites (no missileDataPtr
// local, no shared `goto set_flag` block) -- let c2 tail-merge it, so the
// trampoline keeps its reload and set_flag stays pinned after do_create.

#include "EQGfx_Dx8.h"   // t3dFloatFastSine, t3dSetActorUserData

#include "EQMisc.h"   // EqGetTime 0x004f35e0
#include "EQPMInfo.h"
extern "C" bool __cdecl IsValidSpellIndex(int);    // 0x004d79ea; IsValidSpellIndex
int DoSpellEffect(int effectType, EQ_Spell* spell, EQPlayer* targetEntity, EQPlayer* casterEntity, int positionData, struct EQMissile* missile, unsigned long duration);   // definer's C++ declaration; 0x0052ca8d

// On purpose: the three position steps below read each speed a second time through this inline call. Written as
// MovementSpeedY twice, c2 factors t * v + v * 5.5 into (t + 5.5) * v and the function shrinks (0 of 4);
// the earlier source pinned the second read with a type qualifier instead.
static inline float Speed(float* speed) { return *speed; }


void EQMissile::ProcessMissile()
{
    EQPMInfo* data = ActorInfo;
    unsigned int time = EqGetTime();
    if (time < data->MissileAnimationEndTime)
        return;
    if (data == 0)
        return;

    EQ_Spell* currentSpell = 0;
    float timeScaleFactor;
    int spellEffectType = 1;

    if (data->MissileShooter == 0) {
        unsigned short id = ShooterId;
        EQPlayer* e;
        if (id > 0 && id < 5000)
            e = g_EntityArray[id];
        else
            e = 0;
        data->MissileShooter = e;
        EQPMInfo* md = ActorInfo;
        if (md->MissileShooter == 0) {
            md->MissileFinished = 1;
            return;
        }
    }

    ActorInfo->DeathTimer = EqGetTime() + 120000;

    if (ItemSkill == 9) {
        if (IsValidSpellIndex(DamageOrSpellId)) {   // 0x004d79ea
            int spellId = DamageOrSpellId;
            if (spellId < 0 || spellId >= 0xfa0)
                currentSpell = g_pSpellManager->DefaultSpell;
            else
                currentSpell = g_pSpellManager->Spells[spellId];
            if (currentSpell == 0) {
                ActorInfo->MissileFinished = 1;
                return;
            }
            {
                int t;
            if ((unsigned int)currentSpell->AoeDuration > 0)
                t = EqGetTime() + (unsigned int)currentSpell->AoeDuration;
            else if ((char)currentSpell->TravelType == 3)
                t = EqGetTime() + 30000;
            else
                t = EqGetTime() + 0x32;
            ActorInfo->DeathTimer = t;

            unsigned char tt = currentSpell->TargetType;
            switch (tt) {
            case 8:
            case 0x15:
            case 0x16:
            case 0x17:
            case 0x1c:
                {
                unsigned short id2 = TargetId;
                EQPlayer* en;
                if (id2 > 0 && id2 < 5000)
                    en = g_EntityArray[id2];
                else
                    en = 0;
                if (en != 0) {
                    Y = en->Y;
                    X = en->X;
                    Z = en->Z;
                }
                spellEffectType = 2;
                MovementSpeedY = 0.0f;
                MovementSpeedX = 0.0f;
                MovementSpeedZ = 0.0f;
                MovementSpeed = 0.0f;
                ActorInfo->IsAffectedByGravity = 0;
                }
                break;
            default:
                {
                EQPMInfo* dat = ActorInfo;
                spellEffectType = 1;
                EQPlayer* targetEntity = (dat)->MissileShooter;
                timeScaleFactor = (unsigned int)(EqGetTime() - (int)(targetEntity)->ActorInfo->PhysicsTimer) * 0.02f;
                int race = targetEntity->Race;
                switch (race) {
                case RACE_LAVA_DRAGON:
                case RACE_WURM:
                case RACE_GHOST_DRAGON:
                    {
                    EQPlayer* ent = dat->MissileShooter;
                    float worldPos[3];
                    char r = g_pDisplay->GetDagCoords( // 0x004b360b
                        ent, (int)(ent)->ActorInfo->DagHeadPoint, worldPos);
                    if (r == 1) {
                        Y = MovementSpeedY * 32.5f + worldPos[0];
                        X = MovementSpeedX * 32.5f + worldPos[1];
                        Z = worldPos[2] - 12.0f;
                    }
                    Pitch = -72.0f;
                    MovementSpeedZ = t3dFloatFastSine(-72.0f) * MovementSpeed + MovementSpeedZ;   // 0x007f9994
                    }
                    break;
                }
                if ((char)currentSpell->TravelType == 3) {
                    MovementSpeedZ = 0.0f;
                    goto after_upd;
                }
                Y = timeScaleFactor * MovementSpeedY + Speed(&MovementSpeedY) * 5.5f + Y;
                X = timeScaleFactor * MovementSpeedX + Speed(&MovementSpeedX) * 5.5f + X;
                Z = timeScaleFactor * MovementSpeedZ + Speed(&MovementSpeedZ) * 5.5f + Z;
            after_upd: ;
                }
                break;
            }
            goto do_create;
            }
        }
        ActorInfo->MissileFinished = 1;
        return;
    } else {
        Y = MovementSpeedY + Y;
        X = MovementSpeedX + X;
        Z = MovementSpeedZ + Z;
    }

do_create:
    {
        float rot = 1.0f;
        if (Range == 0) {
            EQPlayer* en = ActorInfo->MissileShooter;
            rot = 1.5f;
            if (en != 0) {
                int race = en->Race;
                switch (race) {
                case RACE_LAVA_DRAGON:
                case RACE_WURM:
                case RACE_GHOST_DRAGON:
                    rot = 20.5f;
                    break;
                }
            }
        } else {
            EQPlayer* en = ActorInfo->MissileShooter;
            if (en != 0) {
                int race = en->Race;
                switch (race) {
                case RACE_LAVA_DRAGON:
                case RACE_WURM:
                case RACE_GHOST_DRAGON:
                    rot = 1.0f;
                    break;
                }
            }
        }
        int actor = ((g_pDisplay)->*(int (CDisplay::*)(char*, float, float, float, float, float, float, int, int))&CDisplay::CreateActor)(   // 0x004b0120 (re-typed: the caller's float / int arguments kept)
            ActorDef,
            Y, X, Z,
            Heading, ViewActorPitch, rot, 1, 0);
        ActorInfo->ActorInstance = (void*)actor;
        EQPMInfo* md3 = ActorInfo;
        if ((int)(md3)->ActorInstance == 0) {
            md3->MissileFinished = 1;
            return;
        }

        t3dSetActorUserData((int)(md3)->ActorInstance, (int)this);   // 0x007f9ad4
        if (Light != 0) {
            int light = g_pDisplay->CreateLight( // 0x004af3d5
                Light, 0.0f,
                Y, X, Z);
            ActorInfo->LightInfo = (void*)light;
        } else {
            ActorInfo->LightInfo = 0;
        }
        if (currentSpell != 0) {
            DoSpellEffect(spellEffectType, currentSpell,   // 0x0052ca8d
                         ActorInfo->MissileShooter, 0, 0,
                         this, (unsigned int)currentSpell->AoeDuration);
        }
        ActorInfo->FollowHeading = Heading;
        ActorInfo->FollowPitch = Pitch;
        ActorInfo->FollowDistance = 2000.0f;
        ActorInfo->PhysicsTimer = EqGetTime();
        ActorInfo->LastAimTime = ActorInfo->PhysicsTimer;
        if (ItemSkill == 9) {
            ActorInfo->LastAimTime += 2000;
            return;
        }
        ActorInfo->LastAimTime += 500;
        return;
    }
}
