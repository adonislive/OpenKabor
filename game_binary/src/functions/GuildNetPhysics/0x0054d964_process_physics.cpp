#include "EQ_Spell.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
#include "SpellManager.h"
class EQPlayer;
#include "EQMissile.h"   // PhysicsBlock: the block process_physics integrates (labelled there)
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c
extern const float g_0x005e8540;   // -0.707f; [1] = the literal 0.8f at 0x005e8544 (data placement)
extern const float g_0x005e85ec;   // 0x005e85ec .rdata 0.99f (const; shared with CDisplay 0x004b234b; defined once, after its last caller)
extern const float g_0x005e8d60;   // 0x005e8d60 .rdata 0.85f (const; shared with 0x0051fd83; defined once, after its last caller)
extern const float g_0x005e8de4;   // 0x005e8de4 .rdata -0.01f (const; defined in GuildNetPhysics_data.cpp)
extern const float g_0x005e8de8;   // 0x005e8de8 .rdata 0.625f (const; defined in GuildNetPhysics_data.cpp)
extern float g_0x00799780; // _g_currentStrafeSpeed
extern int g_0x007b9648; // ZoneID
// 0x0054d964 process_physics
// __cdecl process_physics(EQPlayer* ent, EQMissile* missile, EffectData* effectData): one of the three is set

extern "C" float g_0x007d01dc;          // g_frameTimeMultiplier
// g_0x005e6204: read as 0.1f (data placement: the literal sits at 0x005e6204)
extern "C" float g_0x005e85a4;          // 0.05f
// g_0x005e5368: read as 0.2f (data placement: the literal sits at 0x005e5368)
extern "C" float g_0x005e8d94;          // -128.0f
extern "C" float g_0x005e577c;          // 0.01f
// g_0x005e3c94: read as 0.001f (data placement: the literal sits at 0x005e3c94)

extern "C" bool  __cdecl IsValidSpellIndex(int);                               // 0x004d79ea; IsValidSpellIndex
int DoSpellEffect(int effectType, EQ_Spell* spell, EQPlayer* targetEntity, EQPlayer* casterEntity, int positionData, struct EQMissile* missile, unsigned long duration);   // definer's C++ declaration; 0x0052ca8d
#include "EQMisc.h"   // EqGetTime 0x004f35e0
void __cdecl vehicle_premove(EQPlayer* vehicle);   // definer's C++ declaration; 0x0054d664
void __cdecl vehicle_postmove(EQPlayer* mount);   // definer's C++ declaration; 0x0054d7a9
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
void __cdecl vehicle_premove(EQPlayer* vehicle);   // definer's C++ declaration; 0x0054d664

#include "EQGfx_Dx8.h"   // t3dFloatFastCosine, t3dFloatFastSine, t3dFloatSqrt

#include "EQPlayer.h"
#include "CDisplay.h"
#include "EQPMInfo.h"
struct DAG;
struct ActorInst { char pad[0x20]; float Pitch; };



struct EffectData {
    float Pos[12];                   // 0x00..0x2c
    char pad0[0x74-0x30];
    unsigned int PhysicsTimer;       // 0x74  (was ((int*)effectData)[0x1d])
    char pad1[0x7c-0x78];
    short Type;                      // 0x7c
};


void __cdecl process_physics(EQPlayer* ent, EQMissile* missile, EffectData* effectData)   // 0x0054d964
{
    EQPlayer* self = ent;
    EQPMInfo* actor;
    PhysicsBlock* positionVector;
    float horizontalFriction;
    float interiaFriction;
    float verticalFriction;
    float zFriction;
    float headingAngle;
    float detlaTime;
    float worldPosY;
    float forceX;
    float forceY;
    float forceZ;
    float strafeSpeed;
    int currentTime;
    unsigned int currentTimestamp;
    float tempFloat;
    float dt;

    interiaFriction = 0.0f;
    horizontalFriction = 0.0f;
    verticalFriction = 0.0f;
    zFriction = 0.0f;

    if (ent) {
        actor = ((EQPMInfo*)ent->ActorInfo);
        if (!actor) return;

        EQPlayer** ppMount = &actor->Mount;
        if (actor->Mount != 0) {
            EQPlayer* entity = *ppMount;
            DAG* chestDag = (DAG*)(int)(*ppMount)->ActorInfo->DagPelvisPoint;
            float worldPos[3];
            if (chestDag != 0 && g_pDisplay->GetDagCoords(entity, (int)(chestDag), worldPos) != 0) { // 0x004b360b
                ent->Y = worldPos[0];
                ent->X = worldPos[1];
                ent->Z = worldPos[2];
            } else {
                ent->Y = entity->Y;
                ent->X = entity->X;
                ent->Z = entity->ModelHeightOffset + entity->Z + 1.0f;   // 0x005e780c
            }
            ent->Heading = entity->Heading;
            ent->MovementSpeed = 0.0f;
            ent->MovementSpeedY = 0.0f;
            ent->MovementSpeedX = 0.0f;
            ent->MovementSpeedZ = 0.0f;
            if (ent != g_pSelf) return;
            actor = ((EQPMInfo*)ent->ActorInfo);
            if (actor->ActorInstance && entity->ActorInfo->ActorInstance) {
                ent->ViewActorPitch = (((ActorInst*)entity->ActorInfo->ActorInstance))->Pitch;
            }
            if (actor->MovementSpeedModifier < 0.0f) {   // 0x005e6f4c
                entity->ActorInfo->MovementSpeedModifier = actor->MovementSpeedModifier;
                return;
            }
            entity->ActorInfo->MovementSpeedModifier = 0.0f;
            return;
        }

        if (actor->DelayedSpellEffectTime > 0 && g_pDisplay->GameTimeMs > actor->DelayedSpellEffectTime) {
            if (IsValidSpellIndex(actor->DelayedSpellEffectSpellId)) {   // 0x004d79ea
                actor = ((EQPMInfo*)ent->ActorInfo);
                currentTime = actor->DelayedSpellEffectSpellId;
                EQ_Spell* spell;
                if (currentTime < 0 || currentTime >= 4000)
                    spell = g_pSpellManager->DefaultSpell;
                else
                    spell = g_pSpellManager->Spells[currentTime];
                DoSpellEffect(0, spell, ent, ent, 0, 0, actor->DelayedSpellEffectDuration);   // 0x0052ca8d
            }
            ent->ActorInfo->DelayedSpellEffectTime = 0;
            ent->ActorInfo->DelayedSpellEffectSpellId |= (short)0xffff;
            ent->ActorInfo->DelayedSpellEffectDuration = 0;
        }

        if (ent->ActorInfo->PhysicsTimer < 1) {
            currentTimestamp = EqGetTime();
            ent->ActorInfo->PhysicsTimer = currentTimestamp;
            return;
        }
        if (ent->Race >= 0x8cd) return;

        currentTime = EqGetTime();
        headingAngle = 0.0f;
        dt = (float)(unsigned int)(currentTime - ent->ActorInfo->PhysicsTimer) * 0.02f;   // 0x005e8510
        if (ent == g_pSelf) {
            g_0x007d01dc = dt;
            float k12 = 12.0f;   // 0x005e44d0
            if (dt > k12) g_0x007d01dc = k12;
        }
        if (dt > 3.0f) dt = 3.0f;   // 0x005e8594
        currentTimestamp = EqGetTime();
        self->ActorInfo->PhysicsTimer = currentTimestamp;
        positionVector = (PhysicsBlock*)&self->Y;
        actor = ((EQPMInfo*)self->ActorInfo);
        if (self->StandingState == 0x78 || actor->Animation == 0x10) {
            positionVector->MovementSpeed = 0.0f;
            positionVector->MovementSpeedHeading = 0.0f;
        }
        if (self->Type != 0 && self->Race != RACE_EYE_OF_ZOMM) positionVector->Pitch = 0.0f;
        vehicle_premove(self);   // 0x0054d664
    } else {
        if (missile) {
            EQPMInfo* mp = missile->ActorInfo;
            if (mp->PhysicsTimer < 1) {
                currentTime = EqGetTime();
                missile->ActorInfo->PhysicsTimer = currentTime;
                return;
            }
            currentTime = EqGetTime();
                headingAngle = 0.0f;
            dt = (float)(unsigned int)(currentTime - (int)missile->ActorInfo->PhysicsTimer) * 0.02f;   // 0x005e8510
            if (dt > 3.0f) dt = 3.0f;   // 0x005e8594
            currentTime = EqGetTime();
            positionVector = (PhysicsBlock*)&missile->Y;
            missile->ActorInfo->PhysicsTimer = currentTime;
            actor = missile->ActorInfo;   // EQMissile + 0x3C: the missile's EQPMInfo (the EQMissile ctor news it)
        } else {
            if (effectData == 0) { EQTRACE("player, missile, and effect are NULL!\n"); return; }   // 0x00402314; 0x0061b194
            if (effectData->PhysicsTimer < 1) {
                effectData->PhysicsTimer = EqGetTime();
                return;
            }
            currentTime = EqGetTime();
                headingAngle = 0.0f;
            dt = (float)(unsigned int)(currentTime - effectData->PhysicsTimer) * 0.02f;   // 0x005e8510
            if (dt < (0.001f)) dt = 0.0f;
            if (dt > 3.0f) dt = 3.0f;   // 0x005e8594
            effectData->PhysicsTimer = EqGetTime();
            actor = 0;
            positionVector = (PhysicsBlock*)effectData->Pos;
        }
    }

    forceX = 0.0f;
    forceY = 0.0f;
    forceZ = 0.0f;
    unsigned char strafeDir = strafe_direction;   // 0x007985eb
    if (strafeDir != 0 && self == g_pControlledPlayer &&
        (positionVector->MovementSpeedHeading == 0.0f || positionVector->MovementSpeed == 0.0f)) {   // 0x005e6f4c
        if (g_RunMode != 0) strafeSpeed = self->RunSpeed;   // 0x0079856d
        else strafeSpeed = self->WalkSpeed;
        { float ss = strafeSpeed; strafeSpeed = ss * 0.5f; }   // 0x005e60ec
        if (positionVector->MovementSpeed == 0.0f) strafeSpeed = strafe_speed * strafeSpeed;   // 0x00799780; 0x005e6f4c
        if (strafeDir == 1) {
            float h1;
            h1 = g_pDisplay->FixHeading(positionVector->Heading + 128.0f); // 0x004a2eed
            forceX = t3dFloatFastCosine(h1) * strafeSpeed;   // 0x007f9990
            headingAngle = h1;
            forceY = t3dFloatFastSine(headingAngle) * strafeSpeed;   // 0x007f9994
        } else {
            float h2;
            h2 = g_pDisplay->FixHeading(positionVector->Heading - 128.0f); // 0x004a2eed; 0x005e8500
            forceX = t3dFloatFastCosine(h2) * strafeSpeed;   // 0x007f9990
            headingAngle = h2;
            forceY = t3dFloatFastSine(headingAngle) * strafeSpeed;   // 0x007f9994
        }
    }

    currentTime = 0;
    positionVector->Heading = dt * positionVector->MovementSpeedHeading + positionVector->Heading;
    {
    float k512 = 512.0f;   // 0x005e84f8
    while (positionVector->Heading >= k512) {
        positionVector->Heading = positionVector->Heading - k512;
        if (currentTime > 5) { positionVector->Heading = 0.0f; break; }
        currentTime++;
    }
    currentTime = 0;
    while (positionVector->Heading < 0.0) {   // 0x005e84f0
        positionVector->Heading = (float)(positionVector->Heading) + k512;
        if (currentTime > 5) { positionVector->Heading = 0.0f; break; }
        currentTime++;
    }
    }

    float pitch = dt * positionVector->MovementSpeedPitch + positionVector->ViewActorPitch;
    positionVector->ViewActorPitch = pitch;
    if (pitch < g_0x005e8d94) positionVector->ViewActorPitch = -128.0f;
    if (positionVector->ViewActorPitch > 128.0f) positionVector->ViewActorPitch = 128.0f;   // 0x005e8500
    if (effectData != 0 && effectData->Type == 2)
        positionVector->Pitch = positionVector->ViewActorPitch;

    if (positionVector->MovementSpeed != 0.0f) {   // 0x005e6f4c
        forceX = t3dFloatFastCosine(positionVector->Heading) * positionVector->MovementSpeed + forceX;   // 0x007f9990
        forceY = t3dFloatFastSine(positionVector->Heading) * positionVector->MovementSpeed + forceY;   // 0x007f9994
        if (positionVector->Pitch != 0.0f) {   // 0x005e6f4c
            float fz = (float)(positionVector->MovementSpeed) * t3dFloatFastSine(positionVector->Pitch);   // 0x007f9994
            if (self != 0 && self->LevitationState == 2 && actor->BodyEnvironment == 0 && fz > 0.0f)   // 0x005e6f4c
                fz = 0.0f;
            forceZ = fz;
        }
    }

    if (actor != 0 && actor->LastCollisionType == 6) {
        horizontalFriction = (&g_0x005e8540)[1]; zFriction = (&g_0x005e8540)[1];
        interiaFriction = g_0x005e8de8; verticalFriction = g_0x005e8de8;
    }
    else if (effectData == 0 && actor->IsAffectedByGravity == 1) {
        positionVector->MovementSpeedZ = positionVector->MovementSpeedZ - g_ZoneInfo.Gravity * dt;   // 0x00798928
        unsigned char waterType = actor->BodyEnvironment;
        if (waterType == 0) {
            if (!((self != 0 && self->MyFeetAreOnGround()) || actor->LastCollisionType > 2)) { // 0x0050ba07
                horizontalFriction = 0.0f;
                zFriction = 0.0f;
                interiaFriction = g_0x005e85ec; verticalFriction = g_0x005e85ec;
            } else {
                *(int*)&verticalFriction = 0x3f7d70a4;
                horizontalFriction = actor->MovementFriction2;
                interiaFriction = actor->MovementFriction1;
                zFriction = 0.0f;
            }
        }
        else if (waterType == 5 && StartWorldDisplayZoneIndex == 0xde) {   // 0x007b9648
            *(int*)&horizontalFriction = 0x3ca3d70a;
            *(int*)&interiaFriction = 0x3f59999a;
                zFriction = (0.1f); verticalFriction = (0.1f);
        }
        else if (actor->BodyEnvironment == 5) {
            *(int*)&horizontalFriction = 0x3ccccccd;
            *(int*)&zFriction = 0x3f4ccccd;
            *(int*)&interiaFriction = 0x3f733333;
            *(int*)&verticalFriction = 0x3e4ccccd;
        }
        else if (waterType == 6) {
            *(int*)&horizontalFriction = 0x3ca3d70a;
            *(int*)&zFriction = 0x3f4ccccd;
            *(int*)&interiaFriction = 0x3f70a3d7;
            *(int*)&verticalFriction = 0x3e19999a;
        }
        else if (waterType == 7) {
            *(int*)&horizontalFriction = 0x3ca3d70a;
            *(int*)&zFriction = 0x3f4ccccd;
            *(int*)&interiaFriction = 0x3f70a3d7;
            *(int*)&verticalFriction = 0x3e19999a;
        }
        else if (waterType == 8) {
            *(int*)&horizontalFriction = 0x3ca3d70a;
            *(int*)&zFriction = 0x3f4ccccd;
            *(int*)&interiaFriction = 0x3f70a3d7;
            *(int*)&verticalFriction = 0x3e19999a;
        }
        else if (waterType == 9) {
            *(int*)&horizontalFriction = 0x3ccccccd;
            *(int*)&zFriction = 0x3f4ccccd;
            *(int*)&interiaFriction = 0x3f733333;
            *(int*)&verticalFriction = 0x3e4ccccd;
        }
        else if (waterType == 10) {
            *(int*)&horizontalFriction = 0x3ccccccd;
            *(int*)&zFriction = 0x3f4ccccd;
            *(int*)&interiaFriction = 0x3f733333;
            *(int*)&verticalFriction = 0x3e4ccccd;
        }
    }
    else {

    horizontalFriction = (&g_0x005e8540)[1]; zFriction = (&g_0x005e8540)[1];
    interiaFriction = g_0x005e8de8; verticalFriction = g_0x005e8de8;
    if (self == 0 || self->LevitationState != 2) {
        if (forceX != 0.0f) forceX = forceX * horizontalFriction;   // 0x005e6f4c
        goto LAB_e17b;
    }
    {
        unsigned char waterType;
        if (self->Race != RACE_BOAT && (waterType = actor->BodyEnvironment, waterType != 0)) {
            if (waterType == 5) {
                goto LAB_e0ad;
            } else if (waterType == 6) {
                zFriction = (&g_0x005e8540)[1];
                horizontalFriction = 0.02f;
                interiaFriction = 0.94f;
                verticalFriction = 0.15f;
            } else if (waterType == 7) {
                zFriction = (&g_0x005e8540)[1];
                horizontalFriction = 0.02f;
                interiaFriction = 0.94f;
                verticalFriction = 0.15f;
            } else if (waterType == 8) {
                zFriction = (&g_0x005e8540)[1];
                horizontalFriction = 0.02f;
                interiaFriction = 0.94f;
                verticalFriction = 0.15f;
            } else if (waterType == 9 || waterType == 10) {
LAB_e0ad:
                zFriction = (&g_0x005e8540)[1];
                horizontalFriction = 0.025f;
                interiaFriction = 0.95f;
                verticalFriction = 0.2f;
            }
        }

        float floatResult = g_pDisplay->FindZoneTopZ(positionVector->Y, positionVector->X, actor->FloorZ); // 0x004b3e35
        if (floatResult == (-1.0e+27f)) floatResult = actor->FloorZ;   // 0x005e76f4
        floatResult = positionVector->Z - floatResult;
        float lift;
        if (floatResult > 15.0f) {   // 0x005e44d4
            float bonus = 0.0f;
            if (positionVector->MovementSpeed != 0.0f) bonus = 0.05f;   // 0x005e6f4c
            if (floatResult > 60.0f) {   // 0x005e7810
                { float b2 = bonus; lift = b2 + 0.3f; }   // 0x005e8d5c
                lift = lift * dt;
            } else {
                if (floatResult <= 30.0f) goto LAB_e167;   // 0x005e86d0
                { float b1 = bonus; lift = b1 + (0.2f); }
                lift = lift * dt;
            }
        } else {
            if (self->Race != RACE_BOAT || floatResult <= 0.4f) goto LAB_e17a;   // 0x005e8524
LAB_e167:
            { float dd = dt; lift = dd * (0.1f); }
        }
        { float L = lift; positionVector->MovementSpeedZ = positionVector->MovementSpeedZ - L; }
    }
    }

LAB_e17a:
    if (forceX != 0.0f) forceX = forceX * horizontalFriction;   // 0x005e6f4c
LAB_e17b:
    if (forceY != 0.0f) forceY = forceY * horizontalFriction;   // 0x005e6f4c
    if (forceZ != 0.0f) forceZ = forceZ * zFriction;   // 0x005e6f4c
    if (self != 0) {
        if (self->Race == RACE_SHIP) {
            forceZ = 0.0f;
            positionVector->MovementSpeedZ = 0.0f;
        }
        if ((actor == 0 || actor->Rider == 0) && self->Type == 1 &&
            (positionVector->MovementSpeedY != 0.0f || positionVector->MovementSpeedX != 0.0f)) {   // 0x005e6f4c
            { float ii = interiaFriction; tempFloat = ii * 0.5f; }   // 0x005e60ec
        } else {
            tempFloat = interiaFriction;
        }
    } else {
        if (missile != 0 && missile->Range == 0) {
            verticalFriction = 0.85f;
            tempFloat = g_0x005e8d60;
        } else {
            tempFloat = interiaFriction;
        }
    }
    if (positionVector->MovementSpeedY != 0.0f) positionVector->MovementSpeedY = tempFloat * positionVector->MovementSpeedY;   // 0x005e6f4c
    if (positionVector->MovementSpeedX != 0.0f) positionVector->MovementSpeedX = tempFloat * positionVector->MovementSpeedX;   // 0x005e6f4c
    if (positionVector->MovementSpeedZ != 0.0f) positionVector->MovementSpeedZ = verticalFriction * positionVector->MovementSpeedZ;   // 0x005e6f4c
    positionVector->MovementSpeedY = forceX + positionVector->MovementSpeedY;
    positionVector->MovementSpeedX = forceY + positionVector->MovementSpeedX;
    positionVector->MovementSpeedZ = forceZ + positionVector->MovementSpeedZ;

    if (missile != 0) {
        float mag = t3dFloatSqrt(positionVector->MovementSpeedY * positionVector->MovementSpeedY + positionVector->MovementSpeedX * positionVector->MovementSpeedX);   // 0x007f999c
        if (missile->Range == 0 && mag < g_0x005e85a4) {
            positionVector->MovementSpeedY = 0.0f;
            positionVector->MovementSpeedX = 0.0f;
            positionVector->MovementSpeedZ = 0.0f;
        }
    } else {
        if (self != 0) {
            if (self->Type == 0 && self->ActorInfo->BodyEnvironment == 0) {
                int anim = self->ActorInfo->Animation;
                if ((anim == 0x19 || anim == 0x25) && positionVector->MovementSpeedZ > 0.0f && positionVector->MovementSpeedZ < 1.0f)   // 0x005e6f4c, 0x005e780c
                    positionVector->MovementSpeedZ = 0.0f;
            }
            if (self == g_pControlledPlayer && positionVector->MovementSpeed == 0.0f && self->ActorInfo->BodyEnvironment == 0) {   // 0x005e6f4c
                if (positionVector->MovementSpeedY < g_0x005e577c && positionVector->MovementSpeedY > g_0x005e8de4) positionVector->MovementSpeedY = 0.0f;
                if (positionVector->MovementSpeedX < g_0x005e577c && positionVector->MovementSpeedX > g_0x005e8de4) positionVector->MovementSpeedX = 0.0f;
            }
        }
    }

    positionVector->Y = dt * positionVector->MovementSpeedY + positionVector->Y;
    positionVector->X = dt * positionVector->MovementSpeedX + positionVector->X;
    positionVector->Z = dt * positionVector->MovementSpeedZ + positionVector->Z;

    if (actor != 0) {
        if ((short)actor->LevitationMovementCounter > -1) {
            if ((short)actor->LevitationMovementCounter > 0x200) actor->LevitationMovementCounter = 0;
            positionVector->Z = t3dFloatFastSine((float)(int)(short)actor->LevitationMovementCounter) *   // 0x007f9994
                                actor->LevitationMovementModifier * dt + positionVector->Z;
            actor->LevitationMovementCounter = actor->LevitationMovementCounter + actor->LevitationSize;
        }
        if ((short)actor->DrunkMovementCounter > -1 &&
            (positionVector->MovementSpeedY != 0.0f || positionVector->MovementSpeedX != 0.0f)) {   // 0x005e6f4c
            if ((short)actor->DrunkMovementCounter > 0x200) actor->DrunkMovementCounter = 0;
            float drunk = t3dFloatFastSine((float)(int)(short)actor->DrunkMovementCounter) * actor->DrunkMovementModifier;   // 0x007f9994
            float p3d = positionVector->Heading;
            float h = g_pDisplay->FixHeading(p3d + 128.0f); // 0x004a2eed; 0x005e8500
            positionVector->Y = t3dFloatFastCosine(h) * drunk + positionVector->Y;   // 0x007f9990
            positionVector->X = t3dFloatFastSine(h) * drunk + positionVector->X;   // 0x007f9994
            actor->DrunkMovementCounter = actor->DrunkMovementCounter + actor->DrunkMovementSize;
        }
    }

    if (self != 0) {
        g_pDisplay->CheckForUnderFloor(self); // 0x004b479e
        vehicle_postmove(self);   // 0x0054d7a9
    }
}
