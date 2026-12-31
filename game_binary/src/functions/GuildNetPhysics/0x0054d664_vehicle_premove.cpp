
// 0x0054d664 vehicle_premove
// Reuse deltaX/deltaY/deltaZ locals across both transforms.

#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQPMInfo.h"

#include "EQGfx_Dx8.h"   // t3dCalculateAccurateCoefficientsFromHeadingPitchRoll
extern "C" {
}

void __cdecl vehicle_premove(EQPlayer* vehicle)   // 0x0054d664
{
    if (!vehicle) return;

    unsigned short race = vehicle->Race;
    if (race != RACE_SHIP && race != RACE_LAUNCH && race != RACE_BOAT && race != RACE_GHOST_SHIP) return;

    float matrix[9];
    t3dCalculateAccurateCoefficientsFromHeadingPitchRoll(vehicle->Heading, vehicle->ViewActorPitch, 0.0f, matrix);   // 0x007f989c

    EQPlayer* entity = g_pEntityList;
    while (entity) {
        if ((int)entity->ActorInfo->AttachedEntity == (int)vehicle && entity != vehicle) {
            float deltaX, deltaY, deltaZ;
            deltaX = entity->Y - vehicle->Y;
            deltaY = entity->X - vehicle->X;
            deltaZ = entity->Z - vehicle->Z;
            entity->Y = matrix[0]*deltaX + matrix[1]*deltaY + matrix[2]*deltaZ;
            entity->X = matrix[3]*deltaX + matrix[4]*deltaY + matrix[5]*deltaZ;
            entity->Z = matrix[6]*deltaX + matrix[7]*deltaY + matrix[8]*deltaZ;
            entity->Heading = entity->Heading - vehicle->Heading;
            entity->ViewActorPitch = entity->ViewActorPitch - vehicle->ViewActorPitch;
            deltaX = entity->MovementSpeedY;
            deltaY = entity->MovementSpeedX;
            deltaZ = entity->MovementSpeedZ;
            entity->MovementSpeedY = matrix[0]*deltaX + matrix[1]*deltaY + matrix[2]*deltaZ;
            entity->MovementSpeedX = matrix[3]*deltaX + matrix[4]*deltaY + matrix[5]*deltaZ;
            entity->MovementSpeedZ = matrix[6]*deltaX + matrix[7]*deltaY + matrix[8]*deltaZ;
        }
        entity = entity->Next;
    }
}
