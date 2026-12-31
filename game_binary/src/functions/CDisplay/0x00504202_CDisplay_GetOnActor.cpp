// 0x00504202 CDisplay::GetOnActor(T3D_tagACTORINSTANCE*, EQPlayer*) [__thiscall]

#include "CDisplay.h"

#include "EQGfx_Dx8.h"   // t3dGetActorLocation, t3dFloatFastCosine, t3dFloatFastSine, t3dGetActorCollisionVolume, t3dGetActorUserData, t3dGetSphereRadius, t3dGetScaledActorBoundingRadius


class EQPlayer;


#include "EQPlayer.h"


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQPMInfo.h"




struct Loc3_goa { float x; float y; float z; float heading; float pad0; float pad1; float pad2; };

// 0x00504202
void CDisplay::GetOnActor(T3D_tagACTORINSTANCE* actorInstance, EQPlayer* playerEntity)
{
    Loc3_goa loc;
    float positionOffset;
    float zSum;
    float tmp;
    float bRad;
    float newZPos;
    float newXPos;
    float newYPos;
    float posY;

    if (actorInstance == 0) return;
    if (playerEntity == 0) return;

    unsigned int actorType = t3dGetActorUserData((int)actorInstance);   // 0x007f99d0
    if (actorType >= 0x11) return;
    if (actorType != 6) return;

    t3dGetActorLocation((int)actorInstance, &loc.x);   // 0x007f99c8

    if ((char)playerEntity->ActorInfo->LastCollisionType == 6) {
        float headingDiff = HeadingDiff(loc.heading, playerEntity->Heading, 0); // 0x004a2f3a
        if (headingDiff < 256.0f)
            playerEntity->Heading = loc.heading;
        else
            playerEntity->Heading = FixHeading(loc.heading + 256.0f); // 0x004a2eed
    } else {
        int* cv = (int*)t3dGetActorCollisionVolume((int)playerEntity->ActorInfo->ActorInstance);   // 0x007f99b0
        float radius;
        if (*cv == 0x2a)
            radius = t3dGetSphereRadius(cv);   // 0x007f9a38
        else
            radius = 2.0f;
        if (radius < 2.0f)
            radius = 2.0f;
        positionOffset = radius + 0.5f;
        bRad = t3dGetScaledActorBoundingRadius((int)actorInstance);   // 0x007f9a34
        zSum = loc.z + bRad;
        float distance = TrueDistance(playerEntity->Y, playerEntity->X, // 0x004b1ed3
                                            playerEntity->Z, loc.x, loc.y, zSum, 0.0f);
        if (distance > 25.0f) {   // 0x005e8554
            char* msg = g_pStringTable->getString(STR_YOU_ARE_TOO_FAR_AWAY_FROM, 0); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat(msg); // 0x005380fd
        } else {
            if (bRad * 0.7f + loc.z < playerEntity->Z) {
                if (1.5f < playerEntity->ModelHeightOffset)   // 0x005e4f50
                    newZPos = zSum - playerEntity->ModelHeightOffset;
                else
                    newZPos = 1.5f;   // 0x005e4f50
                tmp = FixHeading(loc.heading + 256.0f); // 0x004a2eed
                zSum = t3dFloatFastCosine(tmp) * positionOffset + loc.x;   // 0x007f9990
                newYPos = t3dFloatFastSine(tmp) * positionOffset + loc.y;   // 0x007f9994
                if (CanIFitHere(playerEntity, zSum, newYPos, newZPos) != 0) { // 0x0050453a
                    playerEntity->Y = zSum;
                    playerEntity->X = newYPos;
                    playerEntity->Z = newZPos;
                    playerEntity->Heading = loc.heading;
                } else {
                    tmp = loc.heading;
                    posY = t3dFloatFastCosine(loc.heading) * positionOffset + loc.x;   // 0x007f9990
                    newYPos = t3dFloatFastSine(tmp) * positionOffset + loc.y;   // 0x007f9994
                    if (CanIFitHere(playerEntity, posY, newYPos, newZPos) == 0) // 0x0050453a
                        return;
                    playerEntity->Y = posY;
                    playerEntity->X = newYPos;
                    playerEntity->Z = newZPos;
                    playerEntity->Heading = FixHeading(loc.heading + 256.0f); // 0x004a2eed
                }
                UpdatePlayerActor(playerEntity); // 0x004af76e
                positionOffset = positionOffset + 2.0f;
                playerEntity->MovementSpeedY = t3dFloatFastCosine(playerEntity->Heading) * positionOffset;   // 0x007f9990
                playerEntity->MovementSpeedX = t3dFloatFastSine(playerEntity->Heading) * positionOffset;   // 0x007f9994
                playerEntity->Pitch = -75.0f;
                playerEntity->MovementSpeedZ = 0.0f;
                playerEntity->MovementSpeed = 0.0f;
                playerEntity->ActorInfo->LastCollisionType = 6;
                playerEntity->ActorInfo->AttachedEntity = 0;
                playerEntity->ActorInfo->CurrentSwitch = 0;
                float fh = (this->*(float (CDisplay::*)(EQPlayer*, float, float, float, int))&CDisplay::GetPlayerFloorHeight)(playerEntity, playerEntity->Y,   // 0x004b3a84 (CDisplay.h: (int, int, float, float, char); the caller's argument types kept)
                                              playerEntity->X, playerEntity->Z + 1.0f, 1);
                if (fh != (-1.0e+27f))   // 0x005e76f4
                    playerEntity->ActorInfo->FloorZ = fh;
            }
        }
    }
}
