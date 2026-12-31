#include "EqSoundManager.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQPlayer.h"
// 0x004da6a2 CDisplay::PlayAnimationSound(EQPlayer*, int)

#include "CDisplay.h"
#include "EQMisc.h"

#include "EQPMInfo.h"



void CDisplay::PlayAnimationSound(EQPlayer* entity, int animationId)
{
    int cachedConstant;
    unsigned int soundId;
    unsigned int sid;
    EQPMInfo* actor;
    int value;
    int selector;
    int weaponType;
    int socialTimers;
    unsigned int* tptr;
    unsigned int tnow;

    cachedConstant = 0;

    if (animationId != entity->ActorInfo->Animation) {
        entity->ActorInfo->Unknown258 = cachedConstant;
        entity->SetCurrentLoopSound(entity->ActorInfo->Sounds[0]); // 0x0051f668
    }
    if (animationId == 0x20) return;
    if (animationId == 0x47) return;
    actor = entity->ActorInfo;
    soundId = 0;
    if (entity->Race == RACE_INVISIBLE_MAN) return;
    if (entity == g_pSelf) {
        if (animationId == 0x11 || animationId == 0x12 || animationId == 0x16 || animationId == 0x17) {
Lab7ed:
            if ((unsigned int)(g_pDisplay->GameTimeMs - actor->LastFootstepTime) > 0x1f4
                && (char)(entity)->IsSneaking == 0) {
                actor->LastFootstepTime = g_pDisplay->GameTimeMs;
                goto Lab81d;
L975:
                entity->SetCurrentLoopSound(soundId); // 0x0051f668
                goto Lad37;
L11call:
                entity->SetCurrentLoopSound(soundId); // 0x0051f668
                goto Lad37;
Lace2:
soundId = 0x7a;
goto Lad39;
Lab81d:
                if (animationId == 0x12) {
                    if ((char)(entity)->IsSneaking == 0) {
                        if (entity == g_pSelf) {
                            soundId = 0x5f;
                            goto L12sw;
                        }
                        soundId = entity->ActorInfo->Sounds[16];
                        if (soundId == 0) goto Lad32;
                        if (soundId != 0x5f) {
                            entity->SetCurrentLoopSound(soundId); // 0x0051f668
                            goto Lad37;
                        }
L12head:
                        cachedConstant = 0;
L12sw:
                        switch (RandNbr() % 4) {
                        case 0: sid = 0x5f; goto Lc0j;
                        case 1: soundId = 0x5e; goto Lad39;
                        case 2: soundId = 0x99; goto Lad39;
                        case 3: soundId = 0x9a; goto Lad39;
                        }
                        goto Lad39;
                    }
                }
                else if (animationId == 0x11) {
                    if ((char)(entity)->IsSneaking == 0) {
                        if (entity == g_pSelf) {
                            soundId = 0x5d;
                        } else {
                            soundId = entity->ActorInfo->Sounds[15];
                            if (soundId == 0) goto Lad32;
                            if (soundId == 0x5d) goto L11sw;
                            goto L11call;
                        }
L11sw:
                        selector = RandNbr() % 4;
                        switch (selector) {
                        case 0: sid = 0x5d; goto Lc1j;
                        case 1: soundId = 0x5c; goto Lad39;
                        case 2: soundId = 0x97; goto Lad39;
                        case 3: soundId = 0x98; goto Lad39;
                        }
                        goto Lad39;
                    }
                }
                else {
                    if (animationId == 0x19) {
                        goto L916;
                    }
                    else if (animationId == 0x25) {
                        goto L933;
                    }
                    else if (animationId == 0x1a) {
                        value = RandNbr();
                        if (value % 100 + 1 < 0x32) {
                            entity->SetCurrentLoopSound(entity->ActorInfo->Sounds[1]); // 0x0051f668
                        } else {
                            entity->SetCurrentLoopSound(entity->ActorInfo->Sounds[2]); // 0x0051f668
                        }
                        soundId = 0;
                        goto Lad39;
                    }
                    else if (animationId == 0x13) {
                        soundId = entity->ActorInfo->Sounds[3];
                        goto Lad32;
                    }
                    else if (animationId == 0x14) {
                        soundId = entity->ActorInfo->Sounds[3];
                        goto Lad32;
                    }
                    else if (animationId == 0x16) {
                        if ((char)(entity)->IsSneaking == 0) {
                            sid = entity->ActorInfo->Sounds[17];
                            goto Lc0j;
                        }
                    }
                    else if (animationId == 0x17) {
                        if ((char)(entity)->IsSneaking == 0) {
                            socialTimers = (int)&entity->ActorInfo->AlternateFootstep;
                            if (*(int*)socialTimers != cachedConstant) {
                                soundId = 0x61;
                                *(int*)socialTimers = cachedConstant;
                            } else {
                                soundId = 0x60;
                                *(int*)socialTimers = 1;
                            }
                            goto Lad39;
                        }
                    }
                    else if (animationId == 0x21) {
                        if ((char)(entity)->IsSneaking == 0) {
                            soundId = 0x62;
                            if (entity->Race == RACE_SKELETON) soundId = 0x1d0;
                            goto Lad39;
                        }
                    }
                    else {
                        if (animationId == 0x24) {
                            if ((char)(entity)->IsSneaking == 0) {
                                soundId = 0x62;
                                goto Lad39;
                            }
                        }
                        else {
                            if (animationId == 0xf) {
                                soundId = entity->ActorInfo->Sounds[10];
                                goto Lad32;
                            }
                            if (animationId == 0x10) {
                                if ((char)(entity)->Type == 0) {
                                    if ((char)(entity)->StandingState != 0x78
                                        && entity->HpCurrent <= cachedConstant) goto Lad37;
                                    soundId = entity->ActorInfo->Sounds[11];
                                    goto Lad32;
                                }
                                if (entity->BodyType >= 0x41) goto Lad37;   // a body type without a client text (GetBodyTypeDesc names none): stays a number
                                soundId = entity->ActorInfo->Sounds[11];
                                goto Lad32;
                            }
                            if (animationId == 1) { soundId = 0x7e; goto Lad39; }
                            if (animationId == 2) {
                                soundId = 0x7a;
                                if (entity->ActorInfo->PrimaryItemType != 5) goto Lad39;
                                goto L96;
                            }
                            else {
                                cachedConstant = 3;
                                if (animationId == cachedConstant) {
                                    soundId = 0x77;
                                    if (entity->ActorInfo->PrimaryItemType != 5) goto Lad39;
                                    goto L96;
                                }
                                if (animationId == 4) { soundId = 0x79; goto Lad39; }
                                if (animationId == 5) {
                                    value = RandNbr();
                                    if (value % cachedConstant + 1 == 1 || entity == g_pSelf) {
                                        soundId = entity->ActorInfo->Sounds[12];
                                    }
                                    weaponType = entity->ActorInfo->PrimaryItemType;
                                    if (weaponType == 5) {
                                        soundId = 0x96;
                                    }
                                    else if (weaponType != 0) {
                                        entity->PlaySoundA(0x76); // 0x0050c23e
                                        if (soundId == 0x82) soundId = 0;
                                    }
                                    else if (soundId == 0) {
                                        switch (RandNbr() % 5 + 1) {
                                        case 1: soundId = 0x7e; break;
                                        case 2: soundId = 0x7a; break;
                                        case 3: soundId = 0x82; break;
                                        case 4: soundId = 0x81; break;
                                        case 5: soundId = 0x76; break;
                                        }
                                    }
                                    if (entity->Race == RACE_LAVA_DRAGON || entity->Race == RACE_DRAGON_SKELETON) {
                                        soundId = entity->ActorInfo->Sounds[12];
                                    }
                                    goto Lad32;
                                }
                                if (animationId == 6) {
                                    soundId = entity->ActorInfo->SecondaryItemType;
                                    if (soundId != 5) {
                                        if (soundId == cachedConstant) { soundId = 0x7c; goto Lad39; }
                                        soundId = (soundId != 0) ? 0x76 : 0x81;
                                        goto Lad39;
                                    }
                                }
                                else {
                                    if (animationId == 7) {
                                        soundId = (((entity->ActorInfo->SecondaryItemType != cachedConstant) - 1) & 5) + 0x77;
                                        goto Lad39;
                                    }
                                    if (animationId == 8) {
                                        value = RandNbr();
                                        if (value % cachedConstant + 1 == 1 || entity == g_pSelf) {
                                            soundId = entity->ActorInfo->Sounds[12];
                                        }
                                        selector = entity->ActorInfo->PrimaryItemType;
                                        if (selector == 5) {
                                            soundId = 0x96;
                                            goto Lad39;
                                        }
                                            if (selector == 0) {
                                                if (soundId == 0) {
                                                    switch (RandNbr() % 5 + 1) {
                                                    case 1: goto Lace7;
                                                    case 2: goto Lace2;
                                                    case 3: goto Lad21;
                                                    case 4: goto Lacdb;
                                                    case 5: goto Lac66;
                                                    default: goto Lad37;
                                                    }
Lace7:
                                                    sid = 0x7e;
                                                    goto Lc1j;
                                                }
                                            }
                                            else goto Laca9;
                                            goto Lad32;
                                    }
                                    else {
                                        if (animationId == 9) { soundId = 0x74; goto Lad39; }
                                        if (animationId == 10) {
                                            value = RandNbr();
                                            if (value % cachedConstant + 1 == 1 || entity == g_pSelf) {
                                                soundId = entity->ActorInfo->Sounds[12];
                                            }
                                            if (entity->ActorInfo->PrimaryItemType != 0) {
Laca9:
                                                entity->PlaySoundA(0x76); // 0x0050c23e
                                                if (soundId == 0x82) soundId = 0;
                                                goto Lad32;
                                            }
                                            switch (RandNbr() % 5 + 1) {
                                            case 1: goto Lace7;
                                            case 2: goto Lace2;
                                            case 3: goto Lad21;
                                            case 4: goto Lacdb;
                                            case 5: soundId = 0x76; goto Lad39;
                                            }
                                        }
                                        else {
                                            if (animationId == 0xb) goto Lad15;
                                            if (animationId == 0x2a) {
                                                soundId = entity->ActorInfo->Sounds[14];
                                                goto Lad32;
                                            }
                                            if (animationId == 0x2b) {
                                                soundId = entity->ActorInfo->Sounds[14];
                                                goto Lad32;
                                            }
                                            if (animationId == 0x2c) {
                                                soundId = entity->ActorInfo->Sounds[14];
                                                goto Lad32;
                                            }
                                            if (animationId == 0x2d) goto Lad15;
                                            if (animationId == 0x2e) goto Lad21;
                                            if (animationId != 0x2f) goto Lad37;
                                            soundId = 0x82;
                                        }
                                        goto Lad32;
                                    }
                                }
                            }
L96:
                            soundId = 0x96;
                            goto Lad39;
Lad21:
                            soundId = 0x82;
                            goto Lad39;
Lacdb:
                            soundId = 0x81;
                            goto Lad39;
Lac66:
                            soundId = 0x76;
                            goto Lad39;
Lad15:
                            soundId = 0x80;
                            goto Lad39;
                        }
                    }
                }
            }
        }
        else {
            if (animationId == 0x25) goto L787;
            if (animationId == 0x19) {
                if ((unsigned int)(g_pDisplay->GameTimeMs - actor->LastFootstepTime) <= 0x258) goto Lad37;
L739s:
                actor->LastFootstepTime = g_pDisplay->GameTimeMs;
                goto L916;
            }
            goto Lab81d;
        }
    }
    else {
        if (animationId == 0x16 || animationId == 0x17) goto Lab7ed;
        if (animationId == 0x25) {
            value = entity->LegalPlayerRace(-1); // 0x0050bd9d
            if (value != 0) {
                actor = entity->ActorInfo;
L787:
                if ((unsigned int)(g_pDisplay->GameTimeMs - actor->LastFootstepTime) <= 0x226) goto Lad37;
                actor->LastFootstepTime = g_pDisplay->GameTimeMs;
                goto L933b;
            }
            actor = entity->ActorInfo;
            if (actor->Sounds[15] == 0) goto Lad37;
            goto L933b;
        }
        else {
            if (animationId != 0x19) goto Lab81d;
            value = entity->LegalPlayerRace(-1); // 0x0050bd9d
            if (value == 0) {
                actor = entity->ActorInfo;
                if (actor->Sounds[15] == 0) goto Lad37;
                goto L916b;
            }
            actor = entity->ActorInfo;
            if ((unsigned int)(g_pDisplay->GameTimeMs - actor->LastFootstepTime) <= 0x258) goto Lad37;
            goto L739s;
        }
    }
    goto Lad37;
L933b:
    value = entity->LegalPlayerRace(-1); // 0x0050bd9d
    if (value == 0) goto Lad37;
    soundId = 0x66;
    goto Lad39;
L916b:
    value = entity->LegalPlayerRace(-1); // 0x0050bd9d
    if (value == 0) goto Lad37;
    soundId = 0x65;
    goto Lad39;
L916:
value = entity->LegalPlayerRace(-1); // 0x0050bd9d
if (value == 0) goto Lad37;
soundId = 0x65;
goto Lad39;
L933:
value = entity->LegalPlayerRace(-1); // 0x0050bd9d
if (value == 0) goto Lad37;
soundId = 0x66;
goto Lad39;
Lc1j:
    soundId = sid;
    goto Lad32;
Lc0j:
    soundId = sid;
Lad32:
    if ((int)soundId >= 0x20) goto Lad39;
Lad37:
    soundId = 0;
Lad39:
    if (entity == g_pSelf
        || entity == g_pSelf->ActorInfo->Mount) {
        if (soundId == 0) return;
        if (g_pEqSoundManager->WaveIsPlaying(soundId)) soundId = 0; // 0x004d5170
    }
    if (soundId != 0) entity->PlaySoundA(soundId); // 0x0050c23e
    return;
}

