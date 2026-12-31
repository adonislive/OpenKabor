extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
extern const float g_0x005e8c98;   // 0x005e8c98 .rdata -3.2f (const: the binary holds it in .rdata; defined in CDisplay_data.cpp)
extern const float g_0x005e8c9c;   // 0x005e8c9c .rdata -2.25f (const; defined in CDisplay_data.cpp)
extern const float g_0x005e8ca4;   // 0x005e8ca4 .rdata -4800.0f (const; defined in CDisplay_data.cpp)
extern int g_0x007b9648; // ZoneID
#include "EQGfx_Dx8.h"   // t3dFloatSqrt
#include "EQ_Character.h"   // the constants this file now names
// 0x004dad79 CDisplay_ProcessAnimation
#include "CDisplay.h"
#include "EQMisc.h"   // number_percent 0x004f36a8
// g_0x005e3c94: read as 0.001f (data placement: the literal sits at 0x005e3c94)


#include "EQPlayer.h"
#include "EQPMInfo.h"




// 0x004dad79
void CDisplay::ProcessAnimation(EQPlayer* entityParam, unsigned int stationary, int roll)   // MovePlayer's fa[3]: 1 when MovementSpeed is 0 and the position did not change (less than 0.001 on every axis in water, less than 0.2 out of it)
{
    EQPlayer* entity = entityParam;
    EQPMInfo* actor = (EQPMInfo*)entity->ActorInfo;
    unsigned char animationId;
    unsigned char blendMode;
    unsigned char isLooping;
    float speedMultiplier;
    unsigned char blendTime;
    char standing;
    short race;
    int animation;
    float speed;
    float factor;
    int animThreshold;

    if (stationary != 0) {
        if (actor->Unknown270 == 1) goto LAB_daf78;
        if (GameTimeMs == (int)actor->SwimStartTime) {
            if (entity->StandingState == 0x6f) {
                (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x18, 1, 0, 1.0e+04f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept); 0x005e8564
                return;
            }
            if ((actor->BodyEnvironment >= 5) ||
                (actor->Animation == 0x25) ||
                (actor->Animation == 0x19)) {
                (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x19, 0, 0, 1.0f, 0);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
                return;
            }
LAB_db115:
            (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x20, 0, 0, 1.0f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
            return;
        } else {
            if ((actor->BodyEnvironment >= 5) &&
                ((race = entity->Race), race != RACE_FISH) &&
                (race != RACE_SHARK) && (race != RACE_PIRANHA)) {
                (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x19, 0, 0, 1.0f, 0);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
                return;
            }
            if (roll == 1) {
                if (entity->Race == RACE_LAVA_DRAGON) {
                    (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x13, 1, 0, 1.5f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept); 0x005e4f50
                    return;
                }
                if (entity->MovementSpeedHeading > 0.0f) {   // 0x005e6f4c
                    if (entity->StandingState != 0x6f) { (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x22, 1, 1, 1.0f, 1); return; }   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
                    goto LAB_16a;
                }
                if (entity->MovementSpeedHeading >= 0.0f) return;   // 0x005e6f4c
                if (entity->StandingState == 0x6f) { (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x16, 1, 0, 1.0f, 1); return; }   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
                (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x22, 1, 0, 1.0f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
                return;
LAB_16a:
                (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x16, 1, 1, 1.0f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
                return;
            }
            if (1000 < (unsigned int)(GameTimeMs - (int)actor->SwimStartTime)) {
                if (entity->StandingState == 0x6f) return;
                roll = number_percent();
                actor->SwimStartTime = GameTimeMs;
                standing = IsStandAnimation(actor->Animation);   // 0x004d92c2
                if (standing == 0) return;
                if (g_EverQuestinfo.AutoAttack != 0) return;   // 0x007f6ffe
                animThreshold = (entity->PetOwnerSpawnId != 0 ? 0x18 : 0) + 0x4b;
                if (entity->Type == 1) goto LAB_daf0f;
                if (roll > animThreshold) {
                    (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x1a, 1, 0, 1.0f, 0);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
                    return;
                }
                (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x20, 0, 0, 1.0f, 0);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
                return;
LAB_daf0f:
                if (roll <= animThreshold) {
                    (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x20, 0, 0, 1.0f, 0);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
                    return;
                }
                race = entity->Race;
                if (race == RACE_LAVA_DRAGON || race == RACE_WURM || race == RACE_GHOST_DRAGON) goto LAB_daf2b;
                (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x1a, 1, 0, 1.0f, 0);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
                return;
LAB_daf2b:
                (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x1a, 1, 0, 1.5f, 0);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept); 0x005e4f50
                return;
            }
            if (entity->StandingState == 0x6f) return;
            if (actor->Animation == 0x25) return;
            if (actor->Animation == 0x19) return;
LAB_daf78:
            (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x20, 0, 0, 1.0f, 0);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
            return;
        }
    }

    // stationary == 0
    blendTime = 0;
    actor->SwimStartTime = 0;
    isLooping = 1;
    blendMode = 0;
    speedMultiplier = 1.0f;
    if (actor->Unknown270 == 1) {
        if (StartWorldDisplayZoneIndex == 0x54 && entity->Y > g_0x005e8ca4) {   // 0x007b9648
            animationId = 0x20;
        } else {
            animation = actor->Animation;
            animationId = 0x12;
            isLooping = 0;
            if (animation != 0x11) {
                if (animation == 0x12) {
                    if (entity->MovementSpeed > 0.0f) goto LAB_dafe8;   // 0x005e6f4c
                    speedMultiplier = 0.5f;   // 0x005e60ec
                    animationId = 0x11;
                    blendMode = 1;
                    goto LAB_dafe6;
                }
                animationId = 0x11;
LAB_dafe6:
                isLooping = 1;
            }
        }
LAB_dafe8:
        (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, animationId, isLooping, blendMode, speedMultiplier, 0);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
        return;
    }
    if ((char)actor->LastCollisionType == 6) {
        if (entity->MovementSpeedZ > 0.0f) {   // 0x005e6f4c
            (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x17, 1, 0, 1.0f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
        } else {
            if (entity->MovementSpeedZ >= 0.0f) return;   // 0x005e6f4c
            (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, 0x17, 1, 1, 1.0f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
        }
        return;
    }
    if (entity->MovementSpeedY >= (0.001f) || entity->MovementSpeedY <= (-0.001f) ||   // 0x005e8ca0
        entity->MovementSpeedX >= (0.001f) || entity->MovementSpeedX <= (-0.001f)) {   // 0x005e8ca0
        speed = t3dFloatSqrt(entity->MovementSpeedY * entity->MovementSpeedY + entity->MovementSpeedX * entity->MovementSpeedX);   // 0x007f999c
        speed = speed * 0.5f + 1.0f;
        isLooping = 0;
        blendTime = 1;
        blendMode = 0;
        if (actor->BodyEnvironment >= 5) {
            animationId = 0x25;
            if (entity->Race == RACE_LAVA_DRAGON && roll == 1) animationId = 0x13;
            (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, animationId, 0, 0, speed, 1);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
            return;
        }
        {
            animationId = 0xff;
            if (actor->FeetEnvironment < 5) {
                if (entity->Race == RACE_HORSE)
                    factor = (entity->RunSpeed - entity->WalkSpeed) * 0.5f + entity->WalkSpeed;   // 0x005e60ec
                else
                    factor = entity->WalkSpeed;
                animThreshold = (entity->StandingState == 0x6f) ? 0x16 : 0x11;
                animationId = (unsigned char)animThreshold;
                if (entity->MovementSpeedZ >= actor->JumpHeightModifier) {
                    animationId = 0x13;
                    isLooping = 1;
                    speed = 1.0f;
                } else {
                    if (entity->MovementSpeedZ < g_0x005e8c98) {
                        animationId = 0x15;
                        blendTime = 1;
                    } else {
                        if (factor < entity->MovementSpeed) goto LAB_db267;
                        if (entity->MovementSpeedZ != 0.0f) blendTime = 0;   // 0x005e6f4c
                    }
                }
            } else if (actor->Animation != 0x19 && actor->Animation != 0x25) {
                if (entity->Race == RACE_HORSE)
                    factor = (entity->RunSpeed - entity->WalkSpeed) * 0.5f + entity->WalkSpeed;   // 0x005e60ec
                else
                    factor = entity->WalkSpeed;
                animationId = 0x11;
                if (factor < entity->MovementSpeed) {
LAB_db267:
                    animationId = 0x12;
                }
            }
            if (entity->MovementSpeed < 0.0f && actor->Animation != 0x25 && actor->Animation != 0x19)   // 0x005e6f4c
                blendMode = 1;
            if ((char)animationId == -1) return;
            (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, animationId, isLooping, blendMode, speed, blendTime);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
            return;
        }
    } else if (actor->BodyEnvironment >= 5) {
        animationId = 0x19;
        if (entity->Race == RACE_LAVA_DRAGON && roll == 1) animationId = 0x13;
        (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, animationId, 1, 0, 1.0f, 0);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
        return;
    } else {
        if (actor->FeetEnvironment >= 5) return;
        factor = actor->JumpHeightModifier;
        if (factor * 0.5f <= entity->MovementSpeedZ) {   // 0x005e60ec
            animationId = 0x14;
            blendTime = 1;
        } else {
            if (entity->MovementSpeedZ < g_0x005e8c9c) {
                animationId = 0x15;
                isLooping = 0;
                blendTime = 1;
            } else {
            if (entity->Race != RACE_LAVA_DRAGON || roll != 1) goto LAB_db115;
            animationId = 0x13;
            }
        }
        (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, animationId, isLooping, 0, 1.0f, blendTime);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
        return;
    }
}
