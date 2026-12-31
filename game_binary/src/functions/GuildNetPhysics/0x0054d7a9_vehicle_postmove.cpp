#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names

// 0x0054d7a9 vehicle_postmove
// Declare ActorLocation at function start (after race check).

#include "EQGfx_Dx8.h"   // t3dCalculateAccurateCoefficientsFromHeadingPitchRoll
extern "C" {
#pragma bss_seg(".datz$007f9ac4")
    int  (__cdecl *_imp__g_0x007f9ac4)(int, int, float*);  // t3dSetActorLocation: this file's placement definition of the pointer
#pragma bss_seg()
}

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy

#include "CDisplay.h"
#include "EQPMInfo.h"
extern "C" char string_CouldnTSetActorLocationForInVehiclePostm[];   // 0x0061b154

struct ActorLocation {
    float x, y, z, h, r;
    float pad0, pad1;
};

void __cdecl vehicle_postmove(EQPlayer* mount)   // 0x0054d7a9
{
    if (!mount) return;

    unsigned short race = mount->Race;
    if (race != RACE_SHIP && race != RACE_LAUNCH && race != RACE_BOAT && race != RACE_GHOST_SHIP) return;

    ActorLocation location;
    float matrix[9];
    t3dCalculateAccurateCoefficientsFromHeadingPitchRoll(mount->Heading, mount->ViewActorPitch, 0.0f, matrix);   // 0x007f989c

    EQPlayer* entity = g_pEntityList;
    while (entity) {
        if ((int)entity->ActorInfo->AttachedEntity == (int)mount && entity != mount) {
            float r1 = matrix[1]*entity->Y + matrix[4]*entity->X + matrix[7]*entity->Z;
            float r2 = matrix[2]*entity->Y + matrix[5]*entity->X + matrix[8]*entity->Z;
            float r0 = matrix[0]*entity->Y + matrix[3]*entity->X + matrix[6]*entity->Z;
            entity->Y = r0 + mount->Y;
            entity->X = r1 + mount->X;
            entity->Z = r2 + mount->Z;
            entity->Heading = entity->Heading + mount->Heading;
            entity->Heading = g_pDisplay->FixHeading(entity->Heading); // 0x004a2eed
            entity->ViewActorPitch = entity->ViewActorPitch + mount->ViewActorPitch;
            entity->ViewActorPitch = g_pDisplay->FixHeading(entity->ViewActorPitch); // 0x004a2eed

            float vr1 = matrix[1]*entity->MovementSpeedY + matrix[4]*entity->MovementSpeedX + matrix[7]*entity->MovementSpeedZ;
            float vr2 = matrix[2]*entity->MovementSpeedY + matrix[5]*entity->MovementSpeedX + matrix[8]*entity->MovementSpeedZ;
            float vr0 = matrix[0]*entity->MovementSpeedY + matrix[3]*entity->MovementSpeedX + matrix[6]*entity->MovementSpeedZ;
            entity->MovementSpeedY = vr0;
            entity->MovementSpeedX = vr1;
            entity->MovementSpeedZ = vr2;

            location.x = entity->Y;
            location.y = entity->X;
            location.z = entity->Z;
            location.h = entity->Heading;
            location.r = entity->ViewActorPitch;
            int result = _imp__t3dSetActorLocation(g_pDisplay->World, (int)entity->ActorInfo->ActorInstance, &location.x);  // 0x007f9ac4
            if (result != 0) {
                EQTRACE(string_CouldnTSetActorLocationForInVehiclePostm, entity->Name);   // 0x00402314; 0x0061b154
            }
        }
        entity = entity->Next;
    }
}
