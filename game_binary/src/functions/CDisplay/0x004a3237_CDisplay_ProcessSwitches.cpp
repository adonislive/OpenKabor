#include "EQ_Spell.h"
#include "EQPlayer.h"
extern const float g_0x005e8508;   // 0x005e8508 .rdata -0.45f (const: the binary holds it in .rdata; defined in CDisplay_data.cpp)
extern int g_0x0063d6d4; // last time
#include "CDisplay.h"
// 0x004a3237 CDisplay_ProcessSwitches
// MMOBUGS's list (EQClasses.cpp:3380), Mac (__ZN8CDisplay15ProcessSwitchesEv) and PPC (ProcessSwitches__8CDisplayFv) name it;
// ours was UpdateDoorStates (label EQSwitch_UpdateDoorStates). It walks the switch list, runs the particle emitters and moves
// the sliding doors through SlideSwitchLeftRight 0x004a3089.
// this = CDisplay* (ECX). ESI = current door. Walks door list at g_0x007f94b8.


extern "C" SpellEffectRecord g_0x0063dec8[];   // the 256 records

#include "EQMisc.h"   // EqGetTime 0x004f35e0
int __cdecl DoParticleEffect(int effectType, SpellEffectRecord* effectData, EQPlayer* sourceEntity, EQPlayer* targetEntity, struct EQEffect* effect, float* customPositionPtr, int actorPtr, unsigned long effectDuration);   // definer's C++ declaration; 0x0052bee2




#include "EQSwitch.h"
#include "EQGfx_Dx8.h"   // t3dSetPCloudDuration
char __stdcall SlideSwitchLeftRight(EQSwitch* door, float defaultSpeed, int changeStateOnComplete, float deltaTime);   // the definer's declaration (?SlideSwitchLeftRight@@YGDPAVEQSwitch@@MHM@Z, 0x004a3089)
void CDisplay::ProcessSwitches()   // 0x004a3237
{
    int zero = 0;
    float movementLimit;
    float movementSpeed = 0.0f;
    float returnSpeed = 0.0f;
    float deltaTime;
    float& L = movementLimit;
    float newValue;
    float fixedHeading;
    float newPosition;
    float dt2;
    float tC;
    float locBuf[7];
    char newState;

    EQSwitch* currentDoor = g_pSwitchList;
    unsigned int elapsedTime = (unsigned int)(EqGetTime() - g_LastDoorUpdateTime);   // 0x0063d6d4
    deltaTime = (float)elapsedTime * 0.02f;   // 0x005e8510
    g_LastDoorUpdateTime = EqGetTime();   // 0x0063d6d4

    EQSwitch* nextDoor;

    unsigned char doorState;
    unsigned char doorValue;
    int state;
    float* positionPtr;
    float* defaultPositionPtr;
    float* switchPtr;

    if (currentDoor != 0)
    do {
        nextDoor = currentDoor->Next;
        if (currentDoor->IsTemplate != 0) {
            currentDoor = nextDoor;
            goto looptest;
        }
        {
            if (currentDoor->SwitchType == 0x35) {
                ProcessParticleEmitter(currentDoor);   // 0x004a3023
                doorValue = currentDoor->State;
                if (currentDoor->State == 1 && currentDoor->Actor == 0) {
                    short effectParam = currentDoor->Param;
                    if (effectParam > 0 && effectParam < 0x100 && g_pSelf != 0) {
                        float doorPos[3];
                        doorPos[0] = currentDoor->Y;
                        doorPos[1] = currentDoor->X;
                        doorPos[2] = currentDoor->Z;
                        currentDoor->Actor = DoParticleEffect(2,   // 0x0052bee2
                            &g_0x0063dec8[currentDoor->Param],
                            g_pSelf, (EQPlayer*)zero, (EQEffect*)zero, doorPos, zero, 43200000);
                    }
                }
                else if (doorValue == 0) {
                    if (currentDoor->Actor != 0) {
                        t3dSetPCloudDuration(World, currentDoor->Actor, 1000);   // 0x007f9b54
                        currentDoor->Actor = zero;
                    }
                }
            }

            doorValue = currentDoor->SwitchType;
            if (doorValue == 0x35 || doorValue < 0x32 || doorValue >= 0x3b) {
                {
                unsigned int timeSinceLastUpdate = (unsigned int)(g_LastDoorUpdateTime - currentDoor->LastChangeTime);   // 0x0063d6d4
                unsigned char op = currentDoor->State;
                char b48 = currentDoor->DefaultState;
                if ((char)op != b48) {
                    if (op == 4) {
                        if (timeSinceLastUpdate <= 0xea60) {
                            currentDoor = nextDoor;
                            goto looptest;
                        }
                        (currentDoor->*(void (EQSwitch::*)(char, int, int))&EQSwitch::ChangeState)((char)currentDoor->DefaultState, zero, zero);   // 0x00521815 (re-typed: the caller's char / int arguments kept)
                    } else {
                        unsigned int stateChangeTime = currentDoor->RepopFrequency();   // 0x0052169e
                        if (stateChangeTime != 0 && timeSinceLastUpdate > stateChangeTime)
                            currentDoor->RepopSwitch();   // 0x005215cd
                    }
                }
                }

                doorValue = currentDoor->SwitchType;
                if (doorValue == 0x35 || doorValue == 0x39 || doorValue == 0x3a)
                    goto a3b1f;

                {
                    doorState = currentDoor->State;
                    if (doorState != 0 && (doorState != 1 || doorValue >= 0x64)) {
                        movementLimit = 128.0f;
                        if (doorValue <= 8) {
                            movementSpeed = 8.0f;
                            doorValue = currentDoor->SwitchType;
                            if (doorValue >= 5 && doorValue <= 7) {
                                movementSpeed = -8.0f;
                                L =-128.0f;
                            }
                            float tA = FixHeading(movementLimit + currentDoor->DefaultHeading); // 0x004a2eed
                            if (movementLimit < 0.0f)
                                L =-movementLimit;
                            if (currentDoor->State == 2) {
                                newValue = deltaTime * movementSpeed + currentDoor->Heading;
                                currentDoor->Heading = newValue;
                                fixedHeading = FixHeading(newValue); // 0x004a2eed
                                currentDoor->Heading = fixedHeading;
                                if (movementLimit <= HeadingDiff(fixedHeading, currentDoor->DefaultHeading, (float*)zero)) { // 0x004a2f3a
                                    currentDoor->Heading = tA;
                                    goto changeToState1;
                                }
                            } else {
                                newValue = currentDoor->Heading - deltaTime * movementSpeed;
                                currentDoor->Heading = newValue;
                                fixedHeading = FixHeading(newValue); // 0x004a2eed
                                currentDoor->Heading = fixedHeading;
                                if (movementLimit <= HeadingDiff(fixedHeading, tA, (float*)zero)) { // 0x004a2f3a
                                    currentDoor->Heading = currentDoor->DefaultHeading;
                                    goto a38ce;
                                }
                            }
                            goto a38f1;
                        }
                        else if (doorValue == 0x28 || doorValue == 0x1e || doorValue == 0x23 || doorValue == 0x82) {
                            state = doorValue;
                            switch (state) {
                            case 0x1e:
                                returnSpeed = 4.0f;
                                movementSpeed = 10.0f;
                                break;
                            case 0x23:
                                returnSpeed = 8.0f;
                                movementSpeed = 16.0f;
                                break;
                            case 0x82:
                                movementSpeed = 16.0f;
                                returnSpeed = 16.0f;
                                L =248.0f;
                                break;
                            default:
                                movementSpeed = 8.0f;
                                returnSpeed = 8.0f;
                                break;
                            }
                            float tB;
                            tB = FixHeading(currentDoor->DefaultPitch - movementLimit); // 0x004a2eed
                            if (movementLimit < 0.0f)
                                L =-movementLimit;
                            doorValue = currentDoor->State;
                            if (doorValue == 2) {
                                if (movementLimit <= HeadingDiff(currentDoor->Pitch, currentDoor->DefaultPitch, (float*)zero)) { // 0x004a2f3a
                                    currentDoor->Pitch = tB;
                                changeToState1:
                                    (currentDoor->*(void (EQSwitch::*)(char, int, int))&EQSwitch::ChangeState)(1, zero, zero);   // 0x00521815 (re-typed: the caller's char / int arguments kept)
                                    goto a38f1;
                                }
                                newValue = currentDoor->Pitch - deltaTime * movementSpeed;
                            } else {
                                if (doorValue != 3)
                                    goto a38f1;
                                if (movementLimit <= HeadingDiff(currentDoor->Pitch, tB, (float*)zero)) { // 0x004a2f3a
                                    currentDoor->Pitch = currentDoor->DefaultPitch;
                                a38ce:
                                    (currentDoor->*(void (EQSwitch::*)(char, int, int))&EQSwitch::ChangeState)(0, zero, zero);   // 0x00521815 (re-typed: the caller's char / int arguments kept)
                                    goto a38f1;
                                }
                                newValue = deltaTime * movementSpeed + currentDoor->Pitch;
                            }
                            currentDoor->Pitch = newValue;
                            currentDoor->Pitch = FixHeading(newValue); // 0x004a2eed
                            goto a38f1;
                        }
                        else if (((doorValue < 0x3c || doorValue > 0x4d) && (doorValue < 0x8c || doorValue > 0x92))
                                 && doorValue != 0x78 && doorValue != 0x3b
                                 && (doorValue < 0x4e || doorValue > 0x51)) {
                            if (doorValue < 10 || doorValue > 0x1b) {
                                if ((doorValue >= 0x64 && doorValue <= 0x6b) || doorValue == 0x73 || doorValue == 0x74) {
                                    switchPtr = &currentDoor->Heading;
                                    if (doorValue >= 0x69)
                                        switchPtr = &currentDoor->Pitch;
                                    tC = currentDoor->TopSpeed(&movementSpeed);   // 0x0052160f
                                    dt2 = deltaTime;
                                    doorValue = currentDoor->State;
                                    if (doorValue == 2) {
                                        newValue = movementSpeed + currentDoor->SpinSpeed;
                                        currentDoor->SpinSpeed = newValue;
                                        if (newValue < tC)
                                            goto a35b3;
                                        goto cs1;
                                    } else if (doorValue == 1) {
                                        float m = tC * deltaTime;
                                        newValue = m;
                                        goto a35b6;
                                    } else {
                                        newValue = currentDoor->SpinSpeed - movementSpeed;
                                        currentDoor->SpinSpeed = newValue;
                                        if (newValue <= 0.0f) {
                                            (currentDoor->*(void (EQSwitch::*)(char, int, int))&EQSwitch::ChangeState)(0, zero, zero);   // 0x00521815 (re-typed: the caller's char / int arguments kept)
                                            goto a35ba;
                                        } else {
                                            goto a35b3;
                                        }
                                    }
                                    goto a35b3;
                                cs1:
                                    (currentDoor->*(void (EQSwitch::*)(char, int, int))&EQSwitch::ChangeState)(1, zero, zero);   // 0x00521815 (re-typed: the caller's char / int arguments kept)
                                    goto a35ba;
                                a35b3:
                                    newValue = newValue * deltaTime;
                                a35b6:
                                    *switchPtr = newValue + *switchPtr;
                                a35ba:
                                    *switchPtr = FixHeading(*switchPtr); // 0x004a2eed
                                    goto a38f1;
                                }
                            } else {
                                // Left on purpose (measured): 0x004a3089 is Mac's CDisplay::SlideSwitchLeftRight(EQSwitch*, float, int, float), a member (these three calls pass this in ECX), but CDisplay.h cannot declare it: adding the declaration, or even only a forward declaration of EQSwitch, changes EQ_CharCreateS::EQ_CharCreateS 0x0043fdd4 (still 0xD11 bytes, other registers). So it stays a free stdcall function of that name, called through the unions u1 / u2 / u3 with this in ECX.
                                union { char (__stdcall* f)(EQSwitch*, float, int, float); char (CDisplay::*m)(EQSwitch*, float, int, float); } u1;   // 0x004a3089: the definer's stdcall free function, called with this in ECX as before
                                u1.f = &::SlideSwitchLeftRight;   // 0x004a3089
                                (this->*u1.m)(currentDoor, 0.0f, 1, deltaTime);
                            }
                            goto a38f1;
                        }
                        else {
                            movementSpeed = 0.25f;
                            newState = 1;
                            state = currentDoor->SwitchType;
                            returnSpeed = 0.25f;
                            if (state <= 0x4f) {
                                if (state < 0x4e) {
                                    if (state <= 0x43) {
                                        if (state < 0x41) {
                                            if (state == 0x3b)
                                                goto useMovementValue;
                                            if (state <= 0x3b || state > 0x3e)
                                                goto applyLimit;
                                            L =8.0f;
                                            movementSpeed = 0.45f;
                                        } else {
                                            L =10.0f;
                                            movementSpeed = 0.45f;
                                        }
                                    } else {
                                        if (state < 0x46)
                                            goto applyLimit;
                                        if (state > 0x48) {
                                            if (state <= 0x4a || state > 0x4d)
                                                goto applyLimit;
                                            L =currentDoor->GetCustomMoveDistance();   // 0x0052230e
                                            if (movementLimit == 0.0f)
                                                L =22.0f;
                                            movementSpeed = 0.45f;
                                        } else {
                                            L =14.0f;
                                            movementSpeed = 0.45f;
                                        }
                                    }
                                } else {
                                    union { char (__stdcall* f)(EQSwitch*, float, int, float); char (CDisplay::*m)(EQSwitch*, float, int, float); } u2;   // 0x004a3089: the definer's stdcall free function, called with this in ECX as before
                                    u2.f = &::SlideSwitchLeftRight;   // 0x004a3089
                                    newState = (this->*u2.m)(currentDoor, 0.0f, 0, deltaTime);
                                useMovementValue:
                                    L =currentDoor->GetCustomMoveDistance();   // 0x0052230e
                                    movementSpeed = 0.45f;   // 0.45; 0x005e850c
                                    returnSpeed = 0.45f;   // 0x005e850c
                                    goto applyLimit;
                                }
                            }
                            else if (state >= 0x50) {
                                if (state > 0x51) {
                                    if (state == 0x78 || state == 0x8c)
                                        goto s78;
                                    if (state != 0x91) {
                                        if (state == 0x92) {
                                            L =-10.0f;
                                            movementSpeed = -1.0f;
                                            returnSpeed = -1.0f;
                                        }
                                    } else {
                                        goto s91;
                                    }
                                    goto applyLimit;
                                s91:
                                    L =-10.0f;
                                    movementSpeed = -0.25f;
                                    goto s78b;
                                s78:
                                    L =-10.0f;
                                    movementSpeed = -1.0f;
                                s78b:
                                    returnSpeed = -0.25f;
                                } else {
                                    union { char (__stdcall* f)(EQSwitch*, float, int, float); char (CDisplay::*m)(EQSwitch*, float, int, float); } u3;   // 0x004a3089: the definer's stdcall free function, called with this in ECX as before
                                    u3.f = &::SlideSwitchLeftRight;   // 0x004a3089
                                    newState = (this->*u3.m)(currentDoor, 0.0f, 0, deltaTime);
                                    L =-currentDoor->GetCustomMoveDistance();   // 0x0052230e
                                    movementSpeed = g_0x005e8508;   // -0.45
                                    returnSpeed = g_0x005e8508;
                                }
                            }
                        applyLimit:
                            newValue = movementLimit + currentDoor->DefaultZ;
                            if (movementLimit < 0.0f)
                                L =-movementLimit;
                            doorValue = currentDoor->State;
                            if (doorValue == 2) {
                                newPosition = deltaTime * movementSpeed + currentDoor->Z;
                                currentDoor->Z = newPosition;
                                float dr = newPosition - currentDoor->DefaultZ;
                                newPosition = (dr < 0.0f) ? -dr : dr;   // 0x005e6f4c
                                if (newPosition >= movementLimit) {
                                    currentDoor->Z = newValue;
                                    (currentDoor->*(void (EQSwitch::*)(char, int, int))&EQSwitch::ChangeState)(1, zero, zero);   // 0x00521815 (re-typed: the caller's char / int arguments kept)
                                    goto a38f1;
                                }
                            } else if (doorValue == 3) {
                                newPosition = currentDoor->Z - deltaTime * returnSpeed;
                                currentDoor->Z = newPosition;
                                float dr = newPosition - newValue;
                                newPosition = (dr < 0.0f) ? -dr : dr;   // 0x005e6f4c
                                if (newPosition >= movementLimit) {
                                    currentDoor->Z = currentDoor->DefaultZ;
                                    if (newState != 0) {
                                        (currentDoor->*(void (EQSwitch::*)(char, int, int))&EQSwitch::ChangeState)(0, zero, zero);   // 0x00521815 (re-typed: the caller's char / int arguments kept)
                                        goto a38f1;
                                    }
                                }
                            }
                        }

                    a38f1:
                        doorValue = currentDoor->SwitchType;
                        if (doorValue == 0x2d || doorValue == 0x6d || doorValue == 0x73 || doorValue == 0x74
                            || doorValue == 0x7d || (doorValue >= 0x96 && doorValue <= 0x98)) {
                            state = doorValue;
                            switch (state) {
                            case 0x7d:
                                returnSpeed = 0.35f;
                                movementSpeed = 0.75f;
                                goto a39c2;
                            case 0x2d:
                            case 0x6d:
                                movementSpeed = -0.05f;
                                returnSpeed = -0.05f;
                                L =-1.0f;
                                goto a39c9;
                            case 0x73:
                                movementSpeed = 0.75f;
                                returnSpeed = 0.75f;
                                L =20.0f;
                                goto a39c9;
                            case 0x74:
                                movementSpeed = 0.75f;
                                returnSpeed = 0.75f;
                                L =40.0f;
                                goto a39c9;
                            case 0x96:
                                returnSpeed = 0.25f;
                                movementSpeed = 1.0f;
                                goto a39c2;
                            case 0x97:
                                movementSpeed = 0.25f;
                                returnSpeed = 0.25f;
                                goto a39c2;
                            case 0x98:
                                movementSpeed = 1.0f;
                                returnSpeed = 1.0f;
                            a39c2:
                                L =10.0f;
                                goto a39c9;
                            default:
                                goto a39c9;
                            }
                        a39c9:
                            if (currentDoor->Heading == 0.0f) {
                                positionPtr = &currentDoor->Y;
                                defaultPositionPtr = &currentDoor->DefaultY;
                            } else if (currentDoor->Heading == 128.0f) {  // 128; 0x005e8500
                                positionPtr = &currentDoor->X;
                                defaultPositionPtr = &currentDoor->DefaultX;
                            } else {
                                if (currentDoor->Heading == 256.0f) {  // 256; 0x005e84dc
                                    positionPtr = &currentDoor->Y;
                                    defaultPositionPtr = &currentDoor->DefaultY;
                                } else {
                                    positionPtr = &currentDoor->X;
                                    defaultPositionPtr = &currentDoor->DefaultX;
                                }
                                movementSpeed = -movementSpeed;
                                returnSpeed = -returnSpeed;
                                L =-movementLimit;
                            }
                            newValue = movementLimit + *defaultPositionPtr;
                            if (movementLimit < 0.0f)
                                L =-movementLimit;
                            doorValue = currentDoor->State;
                            if (doorValue == 2) {
                                newPosition = deltaTime * movementSpeed + *positionPtr;
                                *positionPtr = newPosition;
                                float dr = newPosition - *defaultPositionPtr;
                                newPosition = (dr < 0.0f) ? -dr : dr;   // 0x005e6f4c
                                if (newPosition >= movementLimit) {
                                    *positionPtr = newValue;
                                    (currentDoor->*(void (EQSwitch::*)(char, int, int))&EQSwitch::ChangeState)(1, zero, zero);   // 0x00521815 (re-typed: the caller's char / int arguments kept)
                                }
                            } else if (doorValue == 3) {
                                newPosition = *positionPtr - deltaTime * returnSpeed;
                                *positionPtr = newPosition;
                                float dr = newPosition - newValue;
                                newPosition = (dr < 0.0f) ? -dr : dr;   // 0x005e6f4c
                                if (newPosition >= movementLimit) {
                                    *positionPtr = *defaultPositionPtr;
                                    (currentDoor->*(void (EQSwitch::*)(char, int, int))&EQSwitch::ChangeState)(0, zero, zero);   // 0x00521815 (re-typed: the caller's char / int arguments kept)
                                }
                            }
                        }

                        if (currentDoor->State == 1) {
                            doorValue = currentDoor->SwitchType;
                            if (doorValue != 0x73) {
                                if (doorValue == 0x6d) {
                                    currentDoor->RepopSwitch();   // 0x005215cd
                                } else if (doorValue > 0x6d && doorValue <= 0x98) {
                                    (currentDoor->*(void (EQSwitch::*)(char, int, int))&EQSwitch::ChangeState)(3, zero, zero);   // 0x00521815 (re-typed: the caller's char / int arguments kept)
                                }
                            }
                        }

                        {
                            locBuf[0] = currentDoor->Y;
                            locBuf[1] = currentDoor->X;
                            locBuf[2] = currentDoor->Z;
                            locBuf[3] = currentDoor->Heading;
                            locBuf[4] = currentDoor->Pitch;
                            locBuf[5] = 0.0f;
                            _imp__t3dSetActorLocation(World, currentDoor->Actor, locBuf);   // 0x007f9ac4
                            currentDoor = nextDoor;
                            goto looptest;
                        }
                    }
                }
            }
        }
        currentDoor = nextDoor;
        goto looptest;

    a3b1f:
        doorValue = currentDoor->State;
        if (doorValue == 2) {
            (currentDoor->*(void (EQSwitch::*)(char, int, int))&EQSwitch::ChangeState)(1, zero, zero);   // 0x00521815 (re-typed: the caller's char / int arguments kept)
        } else if (doorValue == 3) {
            (currentDoor->*(void (EQSwitch::*)(char, int, int))&EQSwitch::ChangeState)(0, zero, zero);   // 0x00521815 (re-typed: the caller's char / int arguments kept)
        }

        currentDoor = nextDoor;
    looptest:;
    } while (nextDoor != (EQSwitch*)zero);
}
