#include "CEverQuest.h"   // first (measured): included after StringTable.h, CEverQuest's data members make this function 0xD87 bytes instead of eqgame's 0xD7F
#include "EQ_Character.h"   // the constants this file now names
#include <stddef.h>   // offsetof (YP below)
class EQPlayer;
// 0x00504765 CDisplay::MovePlayer
extern "C" const float g_0x005e577c;   // 0.01f at 0x005e577c (data placement: eqgame reads this one; the literal is 0x005e6200)
// member function (ECX=this), one stack arg (EQPlayer* entityToMove), RET 4 cleans 1
// Register scheme: ESI=entityToMove, EDI=actorPtr(e->Actor), EBX=&e->Y, this@[EBP-0xc]

#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strlen, strncmp (the real C runtime header)
class EQPlayer;

// cdecl free callees
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
void __cdecl vehicle_premove(EQPlayer* vehicle);   // definer's C++ declaration; 0x0054d664
void __cdecl vehicle_postmove(EQPlayer* mount);   // definer's C++ declaration; 0x0054d7a9
// The collision / animation callbacks passed below, by symbol (were raw numbers: no relocation)
int __cdecl ActorFilterIgnoringRider(int, int);      // 0x004b3848 (CDisplay/)
int __cdecl ActorFilter(int);           // 0x004b37d9 (CDisplay/)
int __cdecl DefaultCollsnCallback(int*);          // 0x004b37c7 (CDisplay/)
int __cdecl CollisionCallbackForMove(int, char*);    // 0x0050418b (CDisplay/)

// data globals. Ballast (measured): the five g_0x0060e4xx/e5xx declarations below are unused (their strings are literals now) and stay as five: with six, removing any one left MovePlayer's code identical and removing any two changed it (all 15 pairs), so one was dropped; removing any of these five changes the register allocation
extern "C" char  g_0x0060e454[];   // ballast (one of the five above): unused, the format is a literal
extern "C" char  g_0x0060e4c4[];   // ballast (one of the five above): unused, the text is a literal
extern "C" char  g_0x0060e4ac[];   // ballast (one of the five above): unused, the text is a literal
extern "C" char  g_0x0060e4dc[];   // ballast (one of the five above): unused, the text is a literal
extern "C" char  g_0x0060e518[];   // ballast (one of the five above): unused, the text is a literal
extern int g_0x0063d6c0;  // ViewActor_CameraActorInstance
extern "C" int   g_0x0063be90;
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
extern "C" float g_0x00798578;     // MovementFrictionSlidingA
extern "C" float g_0x0079857c;     // MovementFrictionSlidingB
#include "EQMissile.h"
extern "C" float g_0x0060e44c;     // grass cache X
extern "C" float g_0x0060e450;     // grass cache Y
extern "C" float g_0x0078bd18;

// function-pointer globals (CALL dword ptr [mem])
#include "EQGfx_Dx8.h"   // t3dGetActorLocation, t3dFloatFastCosine, t3dFloatFastSine, t3dSetPointLightXYZ, t3dGetZonesContainingWorldXYZPosition, t3dGetZoneUserData, s3dCollideActorWithWorld, s3dCollideActorWithWorldAlongUnitDirection
struct ReferenceList;   // CDisplay.h (included below)
extern "C" __declspec(dllimport) void __stdcall SetWindowTextA(int hwnd, char* txt);   // 0x005e3294 SetWindowTextA


#include "StringTable.h"







#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQMisc.h"   // EqGetTime 0x004f35e0, RandNbr 0x004f3662 (here, after the class headers: at the top it changes this function by 8 B, measured)
#include "EQPMInfo.h"
// 0x00504765
int CDisplay::MovePlayer(EQPlayer* e)
{
    char teleportFlag;
    float modelHeightOffset;
    union EnvSlot { unsigned char b; float f; } eu;
    unsigned char fa[4];
    unsigned char isSlipperyFlag;
    float movementSpeed;
    EQPMInfo* ap;
    int actorInstance;
    float* cameraRegionPtr;
    int actorFilter;
    float curPos[3];
    float newPos[3];
    float cameraHeightOffset;
    float fallingRate;
    float currentPosition[7];
    float destPosition[7];
    float posOut[7];
    float scratchBuf[3];
    char zoneTagPrefix[256];
    char teleportDestBuffer[256];
    char windowTextBuffer[256];
    EQPlayer* et;
    int collide;
    teleportFlag = 0;
    fa[1] = 0;
    isSlipperyFlag = (unsigned char)((char*)&isSlipperyFlag - (char*)&isSlipperyFlag);
    fa[3] = 0;
    teleportDestBuffer[0] = 0;
    fa[0] = 0;
    fa[2] = 1;
    GameTimeMs = EqGetTime();

    if (e == 0) {
        fdebug((const char*)((int)"** cur_player is NULL (in MovePlayer)!!!!\n"));   // 0x00564b10; 0x0060e540
        return 1;
    }
    if (e->Race >= 0x8cd) {
        EQPMInfo* ap0 = ((EQPMInfo*)e->ActorInfo);
        if ((int)ap0->LightInfo == 0)
            return 1;
        float hbuf[3];
        hbuf[0] = e->Y;
        hbuf[1] = e->X;
        hbuf[2] = e->Z;
        t3dSetPointLightXYZ(World, (int)ap0->LightInfo, hbuf);   // 0x007f9b84
        return 1;
    }

    // Left on purpose (measured): the bytes keep &e->Y in EBX and reach Y..Pitch from it; written as e->Field the
    // object's code differs. YP(field) is that field through yp, by its EQPlayer name (the same constant index).
    float* yp = &e->Y;          // entityYPtr / EBX
#define YP(field) yp[(offsetof(EQPlayer, field) - offsetof(EQPlayer, Y)) / sizeof(float)]
    ap = ((EQPMInfo*)e->ActorInfo);                // actorPtr / EDI
    actorInstance = (int)ap->ActorInstance;
    modelHeightOffset = e->ModelHeightOffset;
    cameraHeightOffset = e->CameraHeightOffset;

    if (g_ShowGrass == 1 && e == g_pSelf) {
        int u = RenderContext;
        float t = *(float*)(u + 0x1ac) - g_0x0060e44c;
        if ((t < 0.0f ? -t : t) <= 2.0f) {
            float t2 = *(float*)(u + 0x1b0) - g_0x0060e450;
            if ((t2 < 0.0f ? -t2 : t2) <= 2.0f) goto L_grass_done;
        }
        updateGrassObjects(); // 0x004b1ffa
        g_0x0060e44c = *(float*)(RenderContext + 0x1ac);
        g_0x0060e450 = *(float*)(RenderContext + 0x1b0);
    }
L_grass_done:
    {
        if ((int)e->ActorInfo->Mount != 0 ||
            e->Race == RACE_SHIP || e->Race == RACE_LAUNCH ||
            e->Race == RACE_BOAT || e->Race == RACE_GHOST_SHIP ||
            (int)e->BodyType >= 0x41)   // a body type without a client text (GetBodyTypeDesc names none): stays a number
            fa[2] = 0;
    }

    if (e->StandingState == 0x6f) {
        movementSpeed = 0.0f;
    } else {
        int race = e->Race;
        if (race == RACE_BARBARIAN || (race > 8 && race <= 0xa)) {
            movementSpeed = modelHeightOffset * 0.5f;
        } else if (modelHeightOffset < 7.25f) {
            movementSpeed = modelHeightOffset * 0.75f;
        } else {
            movementSpeed = 5.4375f;
        }
    }

    if ((int)ap->CurrentSwitch != 0) {   // an int test on purpose: as a pointer test the code differs (measured)
        if (e == g_pSelf)
            e->TouchingSwitch(); // 0x0050b7ac
        else
            ap->CurrentSwitch = 0;
    }

    if (e->Type > 1 && (int)ap->DeathTimer == 0) {
        e->StandingState = 0x78;
        YP(ViewActorPitch) = 0.0f;
        ap->DeathTimer = GameTimeMs;
        int saved = ap->Sounds[11];
        ap->Sounds[11] = 0;
        (this->*(int (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(e, 0x10, 1, 0, 100.5f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's types kept)
        ap->Sounds[11] = saved;
    }

    actorFilter = (int)ActorFilterIgnoringRider;   // 0x004b3848
    if ((int)ap->Rider == 0)
        actorFilter = (int)ActorFilter;   // 0x004b37d9
    (void)actorFilter;
    if (ViewActor == 0)   // 0x0063d6c0
        fdebug((const char*)((int)"viewactor is NULL (in MovePlayer())\n"));   // 0x00564b10; 0x0060e518
    if (actorInstance == 0) {
        fdebug((const char*)((int)"** the_actor is NULL for cur_player (in MovePlayer())!!!!\n"));   // 0x00564b10; 0x0060e4dc
        {
            unsigned char ac = e->Gender;
            unsigned short w = e->Race;
            fdebug((const char*)((int)"%s:race = %d sex = %d"), (int)e->Name, (int)w, (int)ac);   // 0x00564b10; 0x0060e4c4
        }
        return 1;
    }

    t3dGetActorLocation(actorInstance, &currentPosition[0]);   // 0x007f99c8

    curPos[0] = YP(Y);
    curPos[1] = YP(X);
    curPos[2] = YP(Z);
    newPos[0] = YP(Y);
    newPos[1] = YP(X);
    for (int i = 0; i < 7; i++)
        destPosition[i] = currentPosition[i];
    newPos[2] = YP(Z);

    cameraRegionPtr = &CameraY;
    *cameraRegionPtr = YP(Y);
    CameraX = YP(X);
    CameraZ = (YP(Z) - modelHeightOffset) + 0.25f;
    int region = _imp__t3dGetRegionFromWorldAndXYZ(World, cameraRegionPtr);   // 0x007f9a2c

    eu.b = 0;
    if (region != 0 && region != ap->FeetRegion) {
        ap->FeetRegion = region;
        int zr = t3dGetZonesContainingWorldXYZPosition(World, cameraRegionPtr, ZoneList);   // 0x007f9a54
        if (zr == (int)0xffff3d3e && ZoneList != 0)
            ZoneList->Count = 0;

        ReferenceList* cont = ZoneList;
        unsigned int i = 0;
        if (cont->Count > 0) {
            do {
                int* arr = cont->List;
                if (arr != 0) {
                    int zone = arr[i];
                    int ud = t3dGetZoneUserData(zone);   // 0x007f9a58
                    int tagr = _imp__t3dGetObjectTag(   // 0x007f9a20
                        ZoneList->List[i], zoneTagPrefix);
                    if (tagr == (int)0xffff3d3e)
                        fdebug((const char*)((int)"get object tag FAILED!\n"));   // 0x00564b10; 0x0060e4ac
                    unsigned int len = strlen(zoneTagPrefix);  // 0x005c69d0
                    if (len < 0x14 && ud != 0)
                        strcpy(zoneTagPrefix, (char*)ud);  // 0x005c63c0
                    if (strncmp(zoneTagPrefix, "DR", 2) == 0)  // 0x005c87b0; 0x00605324
                        eu.b = 0;
                    else if (strncmp(zoneTagPrefix, "WT", 2) == 0)  // 0x005c87b0; 0x00605320
                        eu.b = 5;
                    else if (strncmp(zoneTagPrefix, (char*)"LA", 2) == 0)  // 0x005c87b0; 0x0060531c
                        eu.b = 7;
                    else if (strncmp(zoneTagPrefix, (char*)"SL", 2) == 0)  // 0x005c87b0; 0x00605318
                        eu.b = 6;
                    else if (strncmp(zoneTagPrefix, (char*)"VW", 2) == 0)  // 0x005c87b0; 0x00605314
                        eu.b = 8;
                    else if (strncmp(zoneTagPrefix, (char*)"W2", 2) == 0)  // 0x005c87b0; 0x00605310
                        eu.b = 9;
                    else if (strncmp(zoneTagPrefix, (char*)"W3", 2) == 0)  // 0x005c87b0; 0x0060530c
                        eu.b = 10;
                    if (zoneTagPrefix[2] == 'P')
                        fa[1] = 1;
                    if (zoneTagPrefix[3] == 'T' && zoneTagPrefix[4] == 'P') {
                        teleportFlag = 1;
                        strcpy(teleportDestBuffer, zoneTagPrefix);  // 0x005c63c0
                    }
                    if (zoneTagPrefix[0x20] == 'S')
                        isSlipperyFlag = 1;
                }
                i++;
                cont = ZoneList;
            } while (i < cont->Count);
        }

        if (isSlipperyFlag != 0) {
            ap->MovementFriction1 = 0.99f;
            ap->MovementFriction2 = 0.02f;
        } else {
            CDisplay* gd = g_pDisplay;   // 0x007f9510
            if (gd->RainActive != 0) {
                if (GameTimeMs > (unsigned int)(int)ap->Unknown174) {
                    int r = RandNbr();
                    r = r % 10000 + 1;
                    if (r < 600)
                        ap->Unknown0C0 = 0.1f;
                    else
                        ap->Unknown0C0 = 0.0f;
                    ap->Unknown174 = r + 1000 + GameTimeMs;
                }
            } else {
                if (gd->SnowActive != 0 &&
                    GameTimeMs > (unsigned int)(int)ap->Unknown174) {
                    int r = RandNbr();
                    r = r % 10000 + 1;
                    if (r < 1000)
                        ap->Unknown0C0 = 0.24f;
                    else
                        ap->Unknown0C0 = 0.0f;
                    ap->Unknown174 = r + 1000 + GameTimeMs;
                }
            }
            ap->MovementFriction1 = g_0x00798578;
            ap->MovementFriction2 = g_0x0079857c;
        }

        if (teleportFlag != 0 && DoTeleport(e, teleportDestBuffer, -1)) // 0x004b40aa
            return 1;
        if (fa[1] != 0 && e == g_pSelf) {
            char* s = g_pStringTable->getString(STR_YOU_HAVE_ENTERED_AN_ARENA_PVP, 0); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat(s); // 0x005380fd
        }
        ap->InPvpRegion = fa[1];
        e->feetEnvironmentChange(eu.b);
    }

    CameraY = YP(Y);
    CameraX = YP(X);
    CameraZ = YP(Z);
    region = _imp__t3dGetRegionFromWorldAndXYZ(World, cameraRegionPtr);   // 0x007f9a2c
    if (region != 0 && region != ap->BodyRegion) {
        ap->BodyRegion = region;
        eu.b = GetEnvironment(*cameraRegionPtr, // 0x007f9510; 0x004b3eeb
            CameraX, CameraZ, 0);
        e->bodyEnvironmentChange(eu.b); // 0x0050baed
    }

    if (e == g_pControlledPlayer) {
        *cameraRegionPtr = YP(Y);
        CameraX = YP(X);
        CameraZ = (YP(Z) - modelHeightOffset) + cameraHeightOffset;
        region = _imp__t3dGetRegionFromWorldAndXYZ(World, cameraRegionPtr);   // 0x007f9a2c
        if (region != 0 && region != ap->HeadRegion) {
            ap->HeadRegion = region;
            eu.b = GetEnvironment(*cameraRegionPtr, // 0x004b3eeb
                CameraX, CameraZ, 0);
            e->headEnvironmentChange(eu.b); // 0x0050bcac
        }
    }

    if (YP(MovementSpeedHeading) != 0.0f || currentPosition[3] != YP(Heading))
        fa[0] = 1;

    if (g_0x0063be90 != 0 && g_pControlledMissile == 0 && e == g_pControlledPlayer) {
        if (YP(MovementSpeedZ) < g_0x0078bd18) {
            g_0x0078bd18 = YP(MovementSpeedZ);
        } else {
            if (YP(MovementSpeedZ) > 0.0f) g_0x0078bd18 = 0.0f;
        }
        sprintf(windowTextBuffer, "XYZ=%1.3f, %1.3f, %1.3f H=%3.1f VP=%3.1f FH=%1.3f VXYZ=%1.4f, %1.4f, %1.4f LVZ=%1.4f",  // 0x005c5f6c; 0x0060e454
            currentPosition[0], currentPosition[1], currentPosition[2], currentPosition[3],
            YP(Pitch), ap->FloorZ,
            YP(MovementSpeedY), YP(MovementSpeedX), YP(MovementSpeedZ), g_0x0078bd18);
        SetWindowTextA(g_HWnd, windowTextBuffer); // 0x005e3294
    }

    float deltaX = curPos[0] - currentPosition[0];
    float tf = curPos[1] - currentPosition[1];
    modelHeightOffset = curPos[2] - currentPosition[2];
    if (deltaX >= 0.001f || deltaX <= -0.001f ||
        tf >= 0.001f || tf <= -0.001f || modelHeightOffset >= 0.001f || modelHeightOffset <= -0.001f) {
        ap->LastCollisionType = 0;
    } else if (ap->BodyEnvironment >= 5) {
        if ((int)ap->SwimStartTime == 0)
            ap->SwimStartTime = GameTimeMs;
        if (YP(MovementSpeed) == 0.0f)
            fa[3] = 1;
    }

    if (deltaX < 0.2f && deltaX > -0.2f && tf < 0.2f && tf > -0.2f &&
        modelHeightOffset < 0.2f && modelHeightOffset > -0.2f && ap->BodyEnvironment < 5) {
        ap = (EQPMInfo*)((char*)ap + 0x180);   // ap re-pointed at its SwimStartTime (+0x180) on purpose (measured): ap->SwimStartTime, or a separate unsigned int* to it, changes the code; the next two lines reach the field through it
        if (*(int*)ap == 0)
            *(int*)ap = GameTimeMs;
        if (YP(MovementSpeed) == 0.0f)
            fa[3] = 1;
    }

    if (fa[2] != 0) {
        if (movementSpeed != 0.0f) {
            currentPosition[2] = currentPosition[2] + movementSpeed;
            curPos[2] = curPos[2] + movementSpeed;
            _imp__t3dSetActorLocation(World, actorInstance, &currentPosition[0]);   // 0x007f9ac4
            currentPosition[2] = currentPosition[2] - movementSpeed;
        }
        collide = s3dCollideActorWithWorld(actorInstance, World, RenderContext, &curPos[0],   // 0x007f97f0
            actorFilter, (int)CollisionCallbackForMove, e,   /* 0x0050418b */ &newPos[0], &scratchBuf[0],   // 0x0050418b
            &fallingRate, 0);
    } else {
        collide = 0;
        fallingRate = 0.0f;
        if (e->Race == RACE_BOAT) {
            modelHeightOffset = 6.0f;
            if (YP(MovementSpeed) < 0.0f) modelHeightOffset = -11.0f;
            float nx = t3dFloatFastCosine(YP(Heading)) * modelHeightOffset + curPos[0];   // 0x007f9990
            modelHeightOffset = t3dFloatFastSine(YP(Heading)) * modelHeightOffset + curPos[1];   // 0x007f9994
            float savedZ = curPos[2];
            float fh = (this->*(float (CDisplay::*)(EQPlayer*, float, float, float, int))&CDisplay::GetPlayerFloorHeight)(e, nx, modelHeightOffset, curPos[2] + 1.0f, 1);   // 0x004b3a84 (re-typed: the caller's types kept)
            eu.f = fh;
            if (fh == -1e27f) eu.f = savedZ;
            unsigned char c = GenericSphereColl(currentPosition[0], currentPosition[1], // 0x004b3c45
                currentPosition[2], nx, modelHeightOffset, savedZ, &curPos[0], &curPos[1], &curPos[2], 2);
            teleportFlag = (char)c;
            float eufv = eu.f;
            unsigned char env = g_pDisplay->GetEnvironment(nx, modelHeightOffset, eufv + *(float*)&g_0x005e577c, 0); // 0x004b3eeb
            if (teleportFlag != 0 || env == 0) {
                vehicle_premove(e);   // 0x0054d664
                newPos[0] = destPosition[0];
                YP(Y) = destPosition[0];
                YP(Heading) = destPosition[3];
                newPos[1] = destPosition[1];
                YP(X) = destPosition[1];
                newPos[2] = destPosition[2];
                YP(Z) = destPosition[2];
                YP(MovementSpeed) = 0.0f;
                YP(MovementSpeedY) = 0.0f;
                YP(MovementSpeedX) = 0.0f;
                YP(MovementSpeedZ) = 0.0f;
                vehicle_postmove(e);   // 0x0054d7a9
                goto L_527e;
            }
            goto L_5298;
        }
        goto L_530a;
    }
L_527e:
    if (collide != 0) {
        YP(Y) = destPosition[0];
        YP(X) = destPosition[1];
        YP(Z) = destPosition[2];
        goto L_531e;
    }
L_5298:
    if (fallingRate > 0.0f) {
        float locBuf2[3];
        et = e;
        int c2 = s3dCollideActorWithWorldAlongUnitDirection(actorInstance, World, RenderContext, &scratchBuf[0],   // 0x007f97f4
            fallingRate, actorFilter, (int)DefaultCollsnCallback, et,   /* 0x004b37c7 */ &newPos[0],   // 0x004b37c7
            &locBuf2[0], (char*)&teleportFlag + 9);
        if (c2 != 0) {
            YP(Y) = destPosition[0];
            YP(X) = destPosition[1];
            YP(Z) = destPosition[2];
        } else {
            YP(Y) = newPos[0];
            YP(X) = newPos[1];
            YP(Z) = newPos[2];
        }
        goto L_531e;
    }
L_530a:
    YP(Y) = newPos[0];
    YP(X) = newPos[1];
    YP(Z) = newPos[2];
L_531e:
    CameraY = YP(Y);
    CameraX = YP(X);
    CameraZ = YP(Z);
    region = _imp__t3dGetRegionFromWorldAndXYZ(World, cameraRegionPtr);   // 0x007f9a2c
    if (region == 0 || CanIFitHere(et, YP(Y), YP(X), YP(Z)) == 0) { // 0x0050453a
        YP(Y) = destPosition[0];
        YP(MovementSpeedY) = 0.0f;
        YP(X) = destPosition[1];
        YP(MovementSpeedX) = 0.0f;
        YP(Z) = destPosition[2];
        YP(MovementSpeedZ) = 0.0f;
    }
    DoFloorCheck(et, YP(Y), YP(X), YP(Z)); // 0x005046cf
    if (fa[2] != 0 && movementSpeed != 0.0f)
        YP(Z) = YP(Z) - movementSpeed;
    PutPlayerOnFloor(et); // 0x004b4572
    {
        int light = (int)et->ActorInfo->LightInfo;
        if (light != 0)
            MoveLight(light, yp); // 0x004b4a9e
    }
    t3dGetActorLocation(actorInstance, &posOut[0]);   // 0x007f99c8
    posOut[0] = YP(Y);
    posOut[1] = YP(X);
    posOut[2] = YP(Z);
    if (et->Race == RACE_EYE_OF_ZOMM) {
        posOut[3] = FixHeading(posOut[3] + 8.0f); // 0x004a2eed
    } else {
        posOut[3] = YP(Heading);
        EQPlayer* mount = (EQPlayer*)(int)et->ActorInfo->Mount;
        if (mount != 0) {
            int mi = (int)mount->ActorInfo->ActorInstance;
            if (mi != 0)
                *(int*)&posOut[4] = *(int*)(mi + 0x20);
        }
    }
    if (destPosition[2] - posOut[2] < 0.001f && destPosition[2] - posOut[2] > -0.001f &&
        YP(MovementSpeedZ) < -1.0f)
        YP(MovementSpeedZ) = -1.0f;
    _imp__t3dSetActorLocation(World, actorInstance, &posOut[0]);   // 0x007f9ac4
    if (AnimatePlayers == 1 && et->Type <= 1)
        ProcessAnimation(et, fa[3], fa[0]); // 0x004dad79
    if (actorInstance == ViewActor)   // 0x0063d6c0
        DoCamAi(et); // 0x004db384
    return 1;
}
