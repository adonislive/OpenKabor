// 0x004ac17f CDisplay_GetNearestPlayerInView
// __thiscall, this=ESI, RET 8 (float maxDist, uchar includePets)

#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"


struct T3D_tagACTORINSTANCE {
    char pad_00[0x60];
    EQPlayer* entity;   // 0x60 (the actor's player)
    char pad_64[0x20];
    T3D_tagACTORINSTANCE* field_84;  // 0x84
};


#include "EQGfx_Dx8.h"   // t3dGetCameraLocation, s3dGetWorldVisibleActorList, t3dGetActorLocation



// 0x004ac17f
T3D_tagACTORINSTANCE* CDisplay::GetNearestPlayerInView(float maxDistance, unsigned char includePets)
{
    T3D_tagACTORINSTANCE* nearestActor = 0;
    float nearestDistance = 0.0f;

    t3dGetCameraLocation(Camera, &CameraY);   // 0x007f99d4
    unsigned int actorCount = s3dGetWorldVisibleActorList(World, Camera, 0, maxDistance, 0x11, &VisibleReferenceList);   // 0x007f9850
    T3D_tagACTORINSTANCE** list = ((T3D_tagACTORINSTANCE**)VisibleReferenceList.List);
    if (actorCount <= 0) goto done;

    {
    unsigned int n = actorCount;
    do {
        T3D_tagACTORINSTANCE* actor;
        EQPlayer* entity;
        actor = *list;
        if (!actor) goto cont;
        entity = actor->entity;
        if ((unsigned int)entity <= 0x10) goto cont;
        if (entity->StructType != 0x3) goto cont;
        if (actor == (T3D_tagACTORINSTANCE*)g_pSelf->ActorInfo->ActorInstance) goto cont;
        if (actor == (T3D_tagACTORINSTANCE*)g_pControlledPlayer->ActorInfo->ActorInstance) goto cont;
        if (!entity) goto cont;
        {
            unsigned char type = entity->Type;
            if (includePets != 0) {
                if (type != 0x1) goto cont;
                unsigned short ownerSpawnId = entity->PetOwnerSpawnId;
                if (ownerSpawnId > 0) {
                    EQPlayer* owner;
                    if (ownerSpawnId < 0x1388) owner = g_EntityArray[(unsigned int)ownerSpawnId];
                    else owner = 0;
                    if (owner != 0) {
                        if ((char)owner->Type == 0) goto cont;
                    }
                }
            } else {
                if (type != 0) goto cont;
            }
            EQPMInfo* actorInfo = entity->ActorInfo;
            unsigned int dt = GameTimeMs - (int)actorInfo->LastRenderTime;
            if (dt > 0x2ee0 && (char)actorInfo->MovementRepeatCount == 0) {
                if (type != 0x1) goto cont;
                if (entity->MovementSpeed != 0.0f) goto cont;   // 0x005e6f4c
            }
            if (IsInvisible(g_pSelf, entity) != 0) goto cont; // 0x004afa90
            EQPMInfo* entityActor = entity->ActorInfo;
            if ((int)entityActor->Rider != 0 && includePets != 0) goto cont;

            float loc[7];
            t3dGetActorLocation((int)actor, loc);   // 0x007f99c8
            float dist = SimpleDistance(CameraY, CameraX, CameraZ, loc[0], loc[1], loc[2], 0.0f); // 0x004b1e64
            if (dist > maxDistance) goto cont;
            if (nearestActor != 0) {
                if (dist >= nearestDistance) goto cont;
            }
            if (GenericSphereColl(CameraY, CameraX, CameraZ + 1.0f, // 0x004b3c45
                             loc[0], loc[1], loc[2] + 2.5f,
                             0, 0, 0, 3)) goto cont;
            nearestActor = actor;
            nearestDistance = dist;
        }
    cont:
        list++;
    } while (--n);
    }

done:
    {
    T3D_tagACTORINSTANCE* ret = 0;
    if (nearestActor != 0) {
        EQPlayer* e = nearestActor->entity;
        if (e->StructType == 0x3) ret = (T3D_tagACTORINSTANCE*)e;
    }
    return ret;
    }
}
