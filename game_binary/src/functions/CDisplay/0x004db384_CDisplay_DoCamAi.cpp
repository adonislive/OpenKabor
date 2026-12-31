#include "CEverQuest.h"
#include "EQ_Character.h"   // the constants this file now names
extern unsigned char g_0x0060924c; // g_previousEnvironmentType
extern unsigned char g_0x006ec6e4; // g_previousCameraView
extern int g_0x006ec6e8; // g_previousRegionId
extern int g_0x006ec6ec; // g_currentRegionId
// 0x004db384 CDisplay_DoCamAi
// Mac (__ZN8CDisplay7DoCamAiEP8EQPlayer) and PPC (DoCamAi__8CDisplayFP8EQPlayer) name it as our code does (MMOBUGS's list has a
// later client's EQPlayer::DoCamAi); the label said DoCamAi_handle_mouselook.

#include "CDisplay.h"
#include "EQMisc.h"   // get_bearing 0x004f3777
class EQPlayer;

#include "EQPlayer.h"
#include "EQPMInfo.h"





extern "C" unsigned char g_0x0063b7c8;  // FogRelatedSkyRelated
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)


int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10


#include "EQGfx_Dx8.h"   // t3dFloatFastCosine, t3dFloatFastSine, t3dFloatSqrt, t3dAngleArcTangentFloat

#pragma optimize("y", off)
// 0x004db384
void CDisplay::DoCamAi(EQPlayer* player)
{
    float loc[7];
    float wp[3];
    float adjustedPlayerHeight;
    int actorInstance;
    int animationId;
    char worldPosResult;
    unsigned short playerRace;
    int functionResult;
    int regionId;
    unsigned char env;
    float trigResult;
    float heightValue;
    float cameraX;
    float xTemp;   // c2's CSE temp for player->X; lands in the reclaimed param
                   // slot [ebp+8]. Decl position is INERT (measured).

    float deltaX, deltaY;

    actorInstance = (int)player->ActorInfo->ActorInstance;

    if (camera_view == 0) {   // 0x0063be68
        animationId = player->ActorInfo->Animation;
        if ((animationId >= 1 && animationId <= 0xb) || (int)player->ActorInfo->Mount != 0) {
            if (player->Pitch < -16.0f) {
                loc[0] = player->Y;
                loc[1] = player->X;
                loc[2] = player->Z;
                loc[3] = player->Heading;
                loc[5] = 0.0f;
                loc[4] = player->Pitch + 16.0f;
                _imp__t3dSetActorLocation(World, actorInstance, &loc[0]);   // 0x007f9ac4
            }
            worldPosResult = GetDagCoords(player, (int)player->ActorInfo->DagHeadPoint, &wp[0]);   // 0x004b360b
            if (worldPosResult != 0) {
                CameraY = wp[0];
                CameraX = wp[1];
                CameraZ = wp[2];
            } else {
                CameraY = player->Y;
                CameraX = player->X;
                CameraZ = (player->Z - player->ModelHeightOffset) + player->CameraHeightOffset;
            }
            playerRace = player->Race;
            // grouped case labels vs duplicated case bodies pick the switch LOWERING.
            // `case 1: case 2: case 0x80: <body> break;` lets c2 range-merge adjacent case values
            switch (playerRace) {
            case RACE_HUMAN:
                CameraY = t3dFloatFastCosine(player->Heading) * 0.5f + CameraY;   // 0x007f9990
                trigResult = t3dFloatFastSine(player->Heading) * 0.5f;   // 0x007f9994
                break;
            case RACE_BARBARIAN:
                CameraY = t3dFloatFastCosine(player->Heading) * 0.5f + CameraY;   // 0x007f9990
                trigResult = t3dFloatFastSine(player->Heading) * 0.5f;   // 0x007f9994
                break;
            case RACE_TROLL:
                CameraY = t3dFloatFastCosine(player->Heading) + CameraY;   // 0x007f9990
                trigResult = t3dFloatFastSine(player->Heading);   // 0x007f9994
                break;
            case RACE_OGRE:
                CameraY = t3dFloatFastCosine(player->Heading) + CameraY;   // 0x007f9990
                trigResult = t3dFloatFastSine(player->Heading);   // 0x007f9994
                break;
            case RACE_WOLF:
                CameraY = t3dFloatFastCosine(player->Heading) + CameraY;   // 0x007f9990
                trigResult = t3dFloatFastSine(player->Heading);   // 0x007f9994
                break;
            case RACE_WOLF_ELEMENTAL:
                CameraY = t3dFloatFastCosine(player->Heading) + CameraY;   // 0x007f9990
                trigResult = t3dFloatFastSine(player->Heading);   // 0x007f9994
                break;
            case RACE_IKSAR:
                CameraY = t3dFloatFastCosine(player->Heading) * 0.5f + CameraY;   // 0x007f9990
                trigResult = t3dFloatFastSine(player->Heading) * 0.5f;   // 0x007f9994
                break;
            default:
                goto LAB_4b3;
            }
            CameraX = trigResult + CameraX;
LAB_4b3:
            if ((int)player->ActorInfo->Mount != 0) {
                CameraY = t3dFloatFastCosine(player->Heading) + CameraY;   // 0x007f9990
                CameraX = t3dFloatFastSine(player->Heading) + CameraX;   // 0x007f9994
            }
            _imp__t3dSetActorInvisible(actorInstance, 0);   // 0x007f9ac0
        } else {
            if (animationId != 0x24 && animationId != 0x21) {
                CameraY = player->Y;
                CameraX = player->X;
                if (player->StandingState != 0x6f) goto LAB_56a;
                CameraZ = player->Z;
                goto after_small;
            } else {
                worldPosResult = GetDagCoords(player, (int)player->ActorInfo->DagHeadPoint, &wp[0]);   // 0x004b360b
                if (worldPosResult != 0) {
                    CameraY = wp[0];
                    CameraX = wp[1];
                    CameraZ = wp[2];
                    goto after_small;
                }
                CameraY = player->Y;
                CameraX = player->X;
                goto LAB_56a;
            }
LAB_56a:
            CameraZ = (player->Z - player->ModelHeightOffset) + player->CameraHeightOffset;
after_small:
            _imp__t3dSetActorInvisible(actorInstance, 1);   // 0x007f9ac0
        }
        CameraHeading = player->Heading;
        { float pv = player->Pitch; CameraPitch = pv; }
        CameraRoll = 0.0f;
        functionResult = _imp__t3dSetCameraLocation(World, Camera, &CameraY);   // 0x007f9ae4
        if (functionResult != 0) {
            fdebug("* 1st Bad Camera Location %f, %f, %f, error_code = %d (SetViewActor)\n", (double)CameraY, (double)CameraX, (double)CameraZ, functionResult);   // 0x00564b10; 0x0060931c
        }
        if (*(unsigned int*)(Camera + 4) > *(unsigned int*)(World + 0x18)) {
            fdebug("(1st) Error: Bad region number in camera (%d)! Cam loc is %f,%f,%f\n", *(unsigned int*)(Camera + 4),   // 0x00564b10; 0x006092d8
                         (double)CameraY, (double)CameraX, (double)CameraZ);
        }
        regionId = _imp__t3dGetRegionFromWorldAndXYZ(World, &CameraY);   // 0x007f9a2c
        if (regionId == 0) goto LAB_998;
        if (regionId == g_0x006ec6e8 && camera_view == g_0x006ec6e4) goto LAB_998;   // 0x0063be68
        g_0x0063b7c8 = 0;
        g_0x006ec6e8 = regionId;
        env = GetEnvironment(CameraY, CameraX, CameraZ, 0);
        g_0x0063b7c8 = env;
        goto LAB_98b;
    } else {
        int currentCameraView = camera_view;   // 0x0063be68
        adjustedPlayerHeight = (player->Z - player->ModelHeightOffset) + player->CameraHeightOffset;
        if (g_pEverQuest->GameState == 5) {
            // FPU min/max clamp -- write the CONSTANT on the LEFT of the compare to get
            // `fld K; fcom [mem]` (K stays in ST0 and is reused by the shared `fstp [mem]` store)
            // instead of `fld mem; fcomp K` (K consumed, needs a second load). The arm whose body
            // is a bare fldz/fld K + jump-to-store must be the FALL-THROUGH -- invert the if.
            if (g_Cameras[currentCameraView].zoom != 0.0f   // 0x00799688 + currentCameraView*0x1C
                    && 2.0f > g_Cameras[currentCameraView].zoom) {   // 0x00799688 + currentCameraView*0x1C
                g_Cameras[currentCameraView].zoom = 2.0f;   // 0x00799688 + currentCameraView*0x1C
            } else if (200.0f < g_Cameras[currentCameraView].zoom) {   // 0x00799688 + currentCameraView*0x1C
                g_Cameras[currentCameraView].zoom = 200.0f;   // 0x00799688 + currentCameraView*0x1C
            }
            if (g_Cameras[currentCameraView].height < 0.0f) {   // 0x00799690 + currentCameraView*0x1C
                g_Cameras[currentCameraView].height = 0.0f;   // 0x00799690 + currentCameraView*0x1C
            } else if (30.0f < g_Cameras[currentCameraView].height) {   // 0x00799690 + currentCameraView*0x1C
                g_Cameras[currentCameraView].height = 30.0f;   // 0x00799690 + currentCameraView*0x1C
            }
        }
LAB_6fc:
        float h = FixHeading(g_Cameras[currentCameraView].heading);   // 0x0079968C + currentCameraView*0x1C
        g_Cameras[camera_view].heading = h;   // 0x0079968C + camera_view*0x1C; 0x0063be68
        if (camera_view == 2) {   // 0x0063be68
            cameraX = (0.0f - (g_Cameras[camera_view].zoom + player->CameraHeightOffset)   // 0x00799688 + camera_view*0x1C; 0x0063be68
                        * t3dFloatFastCosine(player->Heading)) + player->Y;   // 0x007f9990
            xTemp = player->X;
            trigResult = (0.0f - (g_Cameras[camera_view].zoom + player->CameraHeightOffset)   // 0x00799688 + camera_view*0x1C; 0x0063be68
                           * t3dFloatFastSine(player->Heading)) + xTemp;   // 0x007f9994
            {
                float playerHeight = adjustedPlayerHeight;
                float hv2 = playerHeight + g_Cameras[camera_view].height;   // 0x00799690 + camera_view*0x1C; 0x0063be68
                heightValue = hv2;
            }
        } else {
            // a redundant same-type (float) cast on an FP product is a REAL IL node
            // Without it c2 emits the dependent FSTP as a latency filler
            // that SPLITS the following mov reg,[mem] / mov [mem],reg pair; with it, the FSTP is
            // emitted LAST and the int store fills the fadd->fstp gap -- zero byte cost.
            float camOffsetX = (float)(t3dFloatFastCosine(h) * g_Cameras[camera_view].zoom);   // 0x00799688 + camera_view*0x1C; 0x007f9990; 0x0063be68
            xTemp = player->X;
            cameraX = camOffsetX + player->Y;
            trigResult = t3dFloatFastSine(g_Cameras[camera_view].heading)   // 0x0079968C + camera_view*0x1C; 0x007f9994; 0x0063be68
                         * g_Cameras[camera_view].zoom + xTemp;   // 0x00799688 + camera_view*0x1C; 0x0063be68
            heightValue = adjustedPlayerHeight + g_Cameras[camera_view].height;   // 0x00799690 + camera_view*0x1C; 0x0063be68
        }
        GenericSphereColl(player->Y, xTemp, player->Z, cameraX, trigResult, heightValue, // 0x004b3c45
                           &CameraY, &CameraX, &CameraZ, 3);
        if (g_Cameras[camera_view].autoHeading == 0.0f) {   // 0x00799694 + camera_view*0x1C; 0x0063be68
            CameraHeading = player->Heading;
        } else {
            CameraHeading = get_bearing(CameraY, CameraX, player->Y, player->X);
        }
        if (g_Cameras[camera_view].pitch == 0.001f) {   // 0x00799698 + camera_view*0x1C; 0x0063be68
            deltaY = player->Y - CameraY;
            deltaX = player->X - CameraX;
            float deltaZ = player->Z - CameraZ;
            float atanOut;
            trigResult = t3dFloatSqrt(deltaY * deltaY + deltaX * deltaX);   // 0x007f999c
            CameraPitch = t3dAngleArcTangentFloat(deltaZ, trigResult, &atanOut);   // 0x007f9890
        } else {
            CameraPitch = g_Cameras[camera_view].pitch;   // 0x00799698 + camera_view*0x1C; 0x0063be68
        }
        CameraRoll = 0.0f;
        regionId = _imp__t3dSetCameraLocation(World, Camera, &CameraY);   // 0x007f9ae4
        if (regionId != 0) {
            fdebug("* 3rd Bad Camera Location %f, %f, %f, error_code = %d (SetViewActor)\n", (double)CameraY, (double)CameraX, (double)CameraZ, regionId);   // 0x00564b10; 0x00609290
        }
        if (*(unsigned int*)(Camera + 4) > *(unsigned int*)(World + 0x18)) {
            fdebug("Error: Bad region number in camera (%d)! Cam loc is %f,%f,%f\n", *(unsigned int*)(Camera + 4),   // 0x00564b10; 0x00609250
                         (double)CameraY, (double)CameraX, (double)CameraZ);
        }
        regionId = _imp__t3dGetRegionFromWorldAndXYZ(World, &CameraY);   // 0x007f9a2c
        if (regionId == 0) goto LAB_998;
        if (regionId == g_0x006ec6ec && camera_view == g_0x006ec6e4) goto LAB_998;   // 0x0063be68
        g_0x0063b7c8 = 0;
        env = GetEnvironment(CameraY, CameraX, CameraZ, 0);
        g_0x0063b7c8 = env;
        g_0x006ec6ec = regionId;
    }
LAB_98b:
    if (g_0x0060924c != env) g_0x0060924c = env;
LAB_998:
    g_0x006ec6e4 = (unsigned char)camera_view;   // 0x0063be68
}
