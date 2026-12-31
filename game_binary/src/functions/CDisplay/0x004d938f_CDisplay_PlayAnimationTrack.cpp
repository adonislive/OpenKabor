// 0x004d938f CDisplay_PlayAnimationTrack2
// member function (ECX=this), RET 28 (7 stack params), EBP frame.

#include "CDisplay.h"
#include "EQPlayer.h"
#define PL(v)      ((EQPlayer *)(v))          // the player held in the int parameter (the bytes need the int base)
#include "EQMisc.h"   // camera_view
// Left on purpose: eqgame calls EQ_PC::CheckSkillImprove (0x004d0c0e) below with the CDisplay global as its this,
// so those two calls keep a cast of g_pDisplay to EQ_PC*.

// function-pointer globals (indirect calls)
#include "EQGfx_Dx8.h"   // t3dGetActorSprite, t3dGetHierarchicalSpriteDagByIndex, t3dGetDagNumCycles, t3dDagHasPendingTrack, t3dGetDagPendingNumCycles, t3dSetDagSpeed, t3dSetDagReverse, t3dSetDagPendingSpeed, t3dSetDagPendingReverse, t3dGetWorldTime, t3dDagFadeToNewTrack, t3dSetDagPendingOneCycle, t3dSetDagPendingInterpolate, t3dSetDagTrack, t3dRestartDagFromThisTime

#include "EQ_PC.h"   // the real class
#include "EQPMInfo.h"




struct FrameView { int animIdxSlot; int u1; int u2; int u3; int u4; int adSlot; };

#pragma optimize("y", off)
// 0x004d938f
void CDisplay::PlayAnimationTrack(EQPlayer* entity, int animationId, int isLooping, int blendMode, float speedMultiplier, int blendTime, int animationFlags)
{
#define aid animationId
    int flagThreshold;
    int animationData;
    int currentAnimId;
    int fallbackAnimId;
    int sprite;
    int animIdx;
    int aidR;
    unsigned char vA, vB;
    int (*f9a00)(int);

    unsigned short race;
    EQPMInfo* actor;
    int hp;
    unsigned char stand;
    if (aid < 0) return;
    if (aid >= 0x4f) return;
    if (entity == 0) return;
    race = PL(entity)->Race;
    if (race >= 0x14b) return;
    actor = PL(entity)->ActorInfo;
    if (actor == 0) return;
    if ((int)(actor)->ModelInfo == 0) return;
    if ((PL(entity)->HpCurrent < 1) || ((stand = PL(entity)->StandingState) == 0x73) ||
        (stand == 0x78)) {
        if ((aid != 0x10) && (PL(entity)->HpCurrent < 10)) return;
        animationData = (int)(actor)->Prototype;
        if (animationData == 0) return;
        if (*(int*)actor == 0) return;
        goto adReady;
    }
    animationData = (int)(actor)->Prototype;
    if (animationData == 0) return;
    if (*(int*)actor == 0) return;
adReady:
    ;

    if (*(unsigned char*)(animationData + 0x3b0) == 1) {
        flagThreshold = 8;
        if (aid == 0x32) aid = 0x3e;
        else if (aid == 0x3e) aid = 0x32;
    } else {
        flagThreshold = 1;
    }

    if (race == RACE_HORSE) {
        PL(entity)->Pitch = 64.0f;
        if (((int)PL(entity)->ActorInfo->ActorInstance != 0) &&
            (*(float*)((int)PL(entity)->ActorInfo->ActorInstance + 0x20) > 256.0f) &&
            (512.0f - *(float*)((int)PL(entity)->ActorInfo->ActorInstance + 0x20) > 25.0f)) {
            *(float*)((int)PL(entity)->ActorInfo->ActorInstance + 0x20) = -25.0f;
            if ((int)PL(entity)->ActorInfo->Rider != 0)
                *(float*)((int)PL(entity)->ActorInfo->Rider->ActorInfo->ActorInstance + 0x20) = -25.0f;
        }
        PL(entity)->StandingState = 100;
    }

    {
        EQPlayer* mount = PL(entity)->ActorInfo->Mount;
        if (mount != 0) {
            if (mount->MovementSpeed >= mount->RunSpeed) {
                if (IsStandAnimation(aid)) { isLooping = 0; aid = 0x4e; }   // 0x004d92c2
                fallbackAnimId = 0x4e;
            } else {
                int t = aid;
                if (IsStandAnimation(t)) { isLooping = 0; aid = 0x4a; }   // 0x004d92c2
                fallbackAnimId = 0x4a;
            }
        } else {
            fallbackAnimId = aid;
        }
    }

    currentAnimId = animationId;
    if ((unsigned char)animationFlags >= flagThreshold) animationFlags &= 0xffffff00;
    {
        unsigned char* pPrev = &PL(entity)->ActorInfo->AnimationFlags;
        if ((int)*pPrev >= flagThreshold) *pPrev = 0;
    }
    vA = vB = (unsigned char)animationFlags;

    EQPlayer* se = g_pSelf;
    if (PL(entity)->StandingState == 0x6e) {
        if (animationId == 0x1a) goto remap49;
        if (animationId == 0x20) goto remap26;
        if (animationId > 0x26) {
            if (animationId <= 0x29) return;
            if (animationId == 0x47) goto remap26;
            if (animationId == 0x48) goto remap49;
            if (animationId == 0x47) goto remap26;
        }
        if (PL(entity)->MovementSpeed == 0.0f) goto skip2d5c; goto t2d5c;
      remap26:
        if (PL(entity)->Race == RACE_SKELETON) return;
        animationId = 0x26;
        if (animationId == 0x49) goto remap49;
        if ((int)entity != (int)se) goto after6e;
        goto camChk;
      remap49:
        if (PL(entity)->Race == RACE_SKELETON) return;
        animationId = 0x49;
        if ((int)entity != (int)se) goto after6e;
      camChk:
        if (fallbackAnimId != 1) { if (camera_view == 0) return; } else { if (camera_view == 0) return; }   // 0x0063be68
    }
after6e:

    int* ps;
    int slot;
    if (PL(entity)->MovementSpeed == 0.0f) goto skip2d5c;
  t2d5c:
    if ((PL(entity)->BodyType == BODYTYPE_HUMANOID) && ((unsigned char)AnimationIsAttack[animationId] != 0)) {
        fallbackAnimId = 0;
    }
  skip2d5c:
    ps = (int*)(animationData + 0x30 + animationId * 4);
    slot = *ps;
    if (slot != 0) {
        unsigned char* pf = (unsigned char*)(slot + 0x1220);
        if (*pf < 1) *pf = 1;
    }
  afterPF:
    {
        slot = *ps;
        if ((slot == 0) || (*(int*)((unsigned char)animationFlags * 0x244 + 4 + slot) == 0)) {
            if (animationId == 0x26) return;
            if (animationId == 0x49) return;
            animationId = GetAlternateTrackNumber(animationId, entity, (unsigned char*)&animationFlags);   // 0x004d9192
            vA = vB = (unsigned char)animationFlags;
        }
    }

    {
        int slot = *(int*)(animationData + 0x30 + animationId * 4);
        if ((slot == 0) || (*(int*)((unsigned char)animationFlags * 0x244 + 4 + slot) == 0)) {
            animationId = 0x20;
        }
    }
    if (animationId == 0x20) {
        EQPMInfo* actor = PL(entity)->ActorInfo;
        int vs = actor->IdleAnimation;
        if (vs != 0x20) {
            animationId = vs;
            if (AnimationIsAggressive(actor->Animation))   // 0x004d92ff
                PL(entity)->ActorInfo->IdleAnimation = 0x20;
            else
                PL(entity)->ActorInfo->IdleAnimation = 0x47;
            isLooping = 1;
            speedMultiplier = 1.0f;
        } else {
            isLooping = 0;
            speedMultiplier = 1.0f;
            if (AnimationIsAggressive(actor->Animation) == 0) animationId = 0x47;   // 0x004d92ff
        }
    } else if (animationId == 0x1a) {
        EQPMInfo* actor = PL(entity)->ActorInfo;
        if (AnimationIsAggressive(actor->Animation) == 0) {   // 0x004d92ff
            int fp;
            animationId = 0x48;
            fp = *(int*)(animationData + 0x150);
            if ((fp == 0) || (*(int*)((unsigned char)animationFlags * 0x244 + 4 + fp) == 0)) {
                animationId = GetAlternateTrackNumber(animationId, entity, (unsigned char*)&animationFlags);   // 0x004d9192
            }
        }
    }

    int* adp;
    {
        adp = (int*)animationData;
        int slot = adp[0xc + animationId];
        if ((slot == 0) || (*(int*)((unsigned char)animationFlags * 0x244 + 4 + slot) == 0)) {
            int def = adp[0x2c];
            animationId = 0x20;
            if ((def == 0) || (*(int*)((unsigned char)animationFlags * 0x244 + 4 + def) == 0)) {
                animationFlags &= 0xffffff00;
                vA = vB = 0;
                if (adp[0x2c] == 0) return;
                if (*(int*)(adp[0x2c] + 4) == 0) return;
            }
        }
    }

    if (PL(entity)->StandingState != 0x64) {
        if (animationId == 0x20) return;
        if (animationId == 0x22) return;
        if (animationId == 0x47) return;
        if (animationId == 0x1a) return;
        if (animationId == 0x48) return;
        if ((animationId >= 0xc) && (animationId <= 0xf)) return;
    }
    if ((entity != g_pSelf) && ((int)PL(entity)->ActorInfo->AttachedEntity != 0)) {
        if (animationId == 0x15) return;
        if (animationId == 0x19) return;
        if (animationId == 0x25) return;
    }
    if ((PL(entity)->ActorInfo->BodyEnvironment >= 5) && (animationId == 0x24)) return;

    if ((animationId != currentAnimId) && (currentAnimId == fallbackAnimId)) {
        fallbackAnimId = animationId;
        currentAnimId = animationId;
    }

    sprite = t3dGetActorSprite((int)PL(entity)->ActorInfo->ActorInstance, 0, 0);   // 0x007f99cc
    {
        int animation = PL(entity)->ActorInfo->Animation;
        int slot;
        unsigned char idxB;
        if ((animation <= 0) || (animation >= 0x4f) ||
            ((slot = adp[0xc + animation]) == 0)) idxB = 0;
        else idxB = *(unsigned char*)(slot + 0x1220);
        animIdx = idxB;
    }
    {
    int spriteDag;
    {
        spriteDag = t3dGetHierarchicalSpriteDagByIndex(sprite, animIdx);   // 0x007f9a08
        if ((spriteDag == 0) && ((spriteDag = t3dGetHierarchicalSpriteDagByIndex(sprite, 1)) == 0)) return;   // 0x007f9a08
    }

    if ((*(unsigned char*)(animationData + 0x3b0) == 0) && (animationId == 0x21) &&
        (PL(entity)->Race == RACE_SKELETON)) {
        blendMode = 1 - blendMode;
    }

    if (InterruptCurrentAnimation(entity, animationId, blendTime) == 0) {   // 0x004db2ba
        if (t3dGetDagNumCycles((World), spriteDag) < 1) goto visualBlock;   // 0x007f99f4
        if (t3dDagHasPendingTrack(spriteDag) != 0) {   // 0x007f98e4
            if (t3dGetDagPendingNumCycles((World), spriteDag) < 1) goto visualBlock;   // 0x007f99f8
        }
    }
    goto afterVisual;

visualBlock:
    if (animationId <= 0x24) {
        if (animationId == 0x24) goto setVis20;
        if (animationId <= 0) goto afterVis;
        if (animationId <= 0xb) goto setVisId;
        if (animationId <= 0x10) goto afterVis;
        if (animationId <= 0x19) goto setVis20;
        if (animationId == 0x21) goto setVis20;
        goto afterVis;
    } else {
        if (animationId < 0x2d) goto afterVis;
        if (animationId > 0x2f) {
            if (animationId <= 0x4a) goto afterVis;
            if (animationId > 0x4c) goto afterVis;
        } else goto setVisId;
    }
setVis20:
    PL(entity)->ActorInfo->IdleAnimation = 0x20;
    goto afterVis;
setVisId:
    PL(entity)->ActorInfo->IdleAnimation = animationId;
afterVis:
    if (PL(entity)->BodyType != BODYTYPE_HUMANOID) return;
    if ((unsigned char)AnimationIsMovement[animationId] == 0) return;
    aidR = animationId;
    {
        if ((unsigned char)AnimationIsAttack[PL(entity)->ActorInfo->Animation] == 0) return;
        if ((aidR == 0x20) || (aidR == 0x4a) || (aidR == 0x4e)) {
            if ((unsigned char)AnimationIsMovement[PL(entity)->ActorInfo->Animation] != 1) return;
            spriteDag = t3dGetHierarchicalSpriteDagByIndex(sprite, 1);   // 0x007f9a08
            if (spriteDag == 0) return;
            if (t3dGetDagNumCycles((World), spriteDag) < 1) return;   // 0x007f99f4
            if ((t3dDagHasPendingTrack(spriteDag) != 0) && (t3dGetDagPendingNumCycles((World), spriteDag) < 1)) return;   // 0x007f98e4; 0x007f99f8
            currentAnimId = 0;
        } else {
            if ((unsigned char)AnimationIsAttack[PL(entity)->ActorInfo->Animation] != 1) return;
            currentAnimId = 0;
        }
    }

afterVisual:
    if (*(unsigned char*)(animationData + 0x3b0) == 1) {
        if (speedMultiplier == 1.0f) {
            if (IsStandAnimation(currentAnimId)) { if (currentAnimId > 0x11) goto setHalf; goto setHalf; }   // 0x004d92c2
            if (IsIdleAnimation(currentAnimId)) { if (currentAnimId > 0x11) goto setHalf; goto setHalf; }   // 0x004d92e3
            if (currentAnimId == 0x11) {
                if (PL(entity)->Gender == GENDER_FEMALE) speedMultiplier = 0.5f;
            } else {
                if (IsSocialAnimation(currentAnimId)) speedMultiplier = 0.75f; // 0x004d92ad
            }
        } else if (PL(entity)->Race == RACE_SKELETON) {
            if ((unsigned char)animationFlags == 0) {
                if (currentAnimId != 0x11) {
                    if (currentAnimId != 0x12) goto j12; goto setHalf; j12: ;
                } else goto setHalf;
            }
        } else {
            if ((currentAnimId == 0x11) && (PL(entity)->Gender == GENDER_FEMALE))
                speedMultiplier = speedMultiplier * 0.75f;
        }
    } else {
        aidR = animationId;
        unsigned short race = PL(entity)->Race;
        if (race == RACE_HORSE) {
            if (aidR == 0x12) speedMultiplier = speedMultiplier * 0.4f;
            else goto setHalf;
        } else if (((race == RACE_WOLF) || (race == RACE_WOLF_ELEMENTAL)) &&
                   (PL(entity)->Gender == GENDER_NEUTER) && (aidR != 0x11)) {
            goto setHalf;
        }
    }
    goto afterSpeed;
setHalf:
    speedMultiplier = 0.5f;
afterSpeed:

    {
        EQPlayer* mount = PL(entity)->ActorInfo->Mount;
        if (mount != 0) {
            if (((animationId >= 1) && (animationId <= 0x10)) ||
                ((animationId >= 0x2d) && (animationId <= 0x2f))) {
                (((EQ_PC*)g_pDisplay)->*(void (EQ_PC::*)(int, int))&EQ_PC::CheckSkillImprove)((int)entity, 1);   // 0x004d0c0e (re-typed: the caller's int arguments kept, as Fixed row 168)
            } else if (mount->MovementSpeed != 0.0f) {
                (((EQ_PC*)g_pDisplay)->*(void (EQ_PC::*)(int, int))&EQ_PC::CheckSkillImprove)((int)entity, 0);   // 0x004d0c0e (re-typed: the caller's int arguments kept, as Fixed row 168)
            }
        }
    }

    f9a00 = _imp__t3dGetDagTrack;   // 0x007f9a00
    if ((PL(entity)->ActorInfo->Animation == animationId) && (isLooping == 0) &&
        (IsStandAnimation(animationId) == 0) && (animationId != 0x16)) {   // 0x004d92c2
        EQPMInfo* A = PL(entity)->ActorInfo;
        if ((A->AnimationFlags == (unsigned char)animationFlags) &&
            ((PL(entity)->BodyType != BODYTYPE_HUMANOID) ||
             ((*(int*)(animationData + 0x30 + A->Animation * 4) != 0) &&
              (f9a00(spriteDag) ==
               *(int*)(*(int*)(animationData + 0x30 + PL(entity)->ActorInfo->Animation * 4) +
                       ((unsigned int)PL(entity)->ActorInfo->AnimationFlags * 0x91 + (unsigned int)animIdx) * 4))))) {
            short dagIndex;
            if (t3dDagHasPendingTrack(spriteDag) == 0) {   // 0x007f98e4
                dagIndex = 0;
                if (0 < *(short*)(animationData + 0x2c)) {
                    do {
                        int dag = t3dGetHierarchicalSpriteDagByIndex(sprite, dagIndex);   // 0x007f9a08
                        if (dag != 0) {
                            t3dSetDagSpeed(dag, speedMultiplier);   // 0x007f9b10
                            t3dSetDagReverse(dag, blendMode);   // 0x007f9b0c
                        }
                        dagIndex = dagIndex + 1;
                    } while (dagIndex < *(short*)(((FrameView*)&animIdx)->adSlot + 0x2c));
                }
            } else {
                dagIndex = 0;
                if (0 < *(short*)(animationData + 0x2c)) {
                    do {
                        int dag = t3dGetHierarchicalSpriteDagByIndex(sprite, dagIndex);   // 0x007f9a08
                        if (dag != 0) {
                            t3dSetDagPendingSpeed(dag, speedMultiplier);   // 0x007f9b08
                            t3dSetDagPendingReverse(dag, blendMode);   // 0x007f9b04
                        }
                        dagIndex = dagIndex + 1;
                    } while (dagIndex < *(short*)(((FrameView*)&animIdx)->adSlot + 0x2c));
                }
            }
            ChangeAttachmentAnimationTrackSpeeds(entity, blendMode, speedMultiplier); // 0x004da58b
            goto playSound;
        }
    }
    }
    {
    int spriteFlag;

#define BT blendTime
    spriteFlag = 1;
    {
        int dag = t3dGetHierarchicalSpriteDagByIndex(sprite, 0);   // 0x007f9a08
        if ((dag == 0) || (f9a00(dag) == 0)) spriteFlag = 0;
    }
    animIdx = t3dGetWorldTime((World));   // 0x007f9a50
    for (BT = 0; (short)BT < *(short*)(animationData + 0x2c); blendTime = BT + 1) {  // f7r6b: real for loop, BT init post-call
            if ((short)BT >= 0x91) break;
            int i = (short)BT;
            int dag = t3dGetHierarchicalSpriteDagByIndex(sprite, i);   // 0x007f9a08
            int track;
            int animationTable;
            if (fallbackAnimId == currentAnimId) {
                animationTable = *(int*)(animationData + 0x30 + animationId * 4);
                if (animationTable != 0) {
                    track = *(int*)(animationTable + ((unsigned int)(unsigned char)animationFlags * 0x91 + i) * 4);
                    if (dag == 0) goto nextIter; goto emitBody;
                }
                track = 0; if (dag == 0) goto nextIter; goto emitBody;
            } else if (*(int*)(animationData + 0x16c + i * 4) == 0) {
                int fb;
                fb = ((FrameView*)&animIdx)->u2;
                if (fb == 0) goto nextIter;
                animationTable = *(int*)(animationData + 0x30 + fb * 4);
                if (animationTable == 0) {
            zeroVariant:
                    track = 0;
                    if (dag == 0) goto nextIter; goto emitBody;
                }
                track = *(int*)(animationTable + ((unsigned int)vB * 0x91 + i) * 4);
                if (dag == 0) goto nextIter; goto emitBody;
            } else {
                int cu = currentAnimId;
                if ((cu >> cu) != cu) goto cuL;
            cuL:
                if (cu == 0) goto nextIter;
                animationTable = *(int*)(animationData + 0x30 + cu * 4);
                if (animationTable == 0) { track = 0; goto emit; }
                track = *(int*)(animationTable + ((unsigned int)vA * 0x91 + i) * 4);
            }
        emit:
            if (dag == 0) goto nextIter;
          emitBody:
                if (spriteFlag) {
                    t3dDagFadeToNewTrack(dag, track, (World), 100);   // 0x007f98e0
                    t3dSetDagPendingOneCycle(dag, isLooping);   // 0x007f9b00
                    t3dSetDagPendingInterpolate(dag, 1);   // 0x007f9afc
                    t3dSetDagPendingSpeed(dag, speedMultiplier);   // 0x007f9b08
                    t3dSetDagPendingReverse(dag, blendMode);   // 0x007f9b04
                } else {
                    t3dSetDagTrack(dag, track);   // 0x007f9b20
                    t3dRestartDagFromThisTime(dag, *(int*)((char*)&animIdx + ((char*)&animIdx - (char*)&animIdx)));   // 0x007f9aac
                    _imp__t3dSetDagOneCycle(dag, isLooping);   // 0x007f9af8
                    _imp__t3dSetDagInterpolate(dag, 1);   // 0x007f9af4
                    t3dSetDagSpeed(dag, speedMultiplier);   // 0x007f9b10
                    t3dSetDagReverse(dag, blendMode);   // 0x007f9b0c
                }
        nextIter:
            ;
        }
#undef BT
    PlayAttachmentAnimationTracks(entity, currentAnimId, fallbackAnimId, isLooping, blendMode, speedMultiplier, spriteFlag, animationFlags);
    }

playSound:
    PlayAnimationSound(entity, animationId);
    PL(entity)->ActorInfo->Animation = animationId;
    PL(entity)->ActorInfo->AnimationFlags = (unsigned char)animationFlags;
}
#pragma optimize("y", on)
