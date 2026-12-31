#include "EQPlayer.h"
// c09: Dive 108 inverse -- a single dominating def is REMATERIALISABLE and gets outranked.
// The +0xf0 join has 3 predecessors (the bodytype arms). Give `owner` a def on EACH arm (3
// register-def edges) while `self` keeps its single def at the join. Arms are identical single
// statements -> cross-jump merges them back into the one `mov ax,[esi+0x96]` at the join.
#pragma optimize("y", off)



#include "EQ_Character.h"
#include "CDisplay.h"
#include "EQPMInfo.h"
// 0x004bfb72

int EQ_Character::FindClosest(int entityTypeFilter, int bodyTypeFilter1, int bodyTypeFilter2, int bodyTypeFilter3)
{
    EQPlayer* p = g_pEntityList;
    EQPlayer* closest = 0;
    float closestDist = 10000.0f;
    if (SpawnInfo == 0)
        return 0;
    if (entityTypeFilter == 0) {
        for (; p != 0; p = p->Next) {
            if (p->Type == 2 || p->Type == 3) {
                EQPlayer* self = SpawnInfo;
                float d = g_pDisplay->SimpleDistance(self->Y, self->X, self->Z, p->Y, p->X, p->Z, 0.0f); // 0x004b1e64
                if (d < closestDist) {
                    closestDist = d;
                    closest = p;
                }
            }
        }
    } else if (entityTypeFilter == 1) {
        for (; p != 0; p = p->Next) {
            if (p->Type == 1 && p->ActorInfo != 0) {
              if ((int)p->ActorInfo->Rider == 0) {
                unsigned short owner;
                if (p->BodyType == bodyTypeFilter1)
                    owner = p->PetOwnerSpawnId;
                else if (p->BodyType == bodyTypeFilter2)
                    owner = p->PetOwnerSpawnId;
                else if (p->BodyType == bodyTypeFilter3)
                    owner = p->PetOwnerSpawnId;
                else
                    goto next_spawn;
                {
                EQPlayer* self = SpawnInfo;
                if (owner != self->SpawnId) {
                    if (owner > 0) {
                        EQPlayer* petOwner;
                        if (owner < 5000)
                            petOwner = g_EntityArray[owner];
                        else
                            petOwner = 0;
                        if (petOwner != 0 && (char)(petOwner)->Type == 0)
                            goto next_spawn;
                    }
                    float d = g_pDisplay->SimpleDistance(self->Y, self->X, self->Z, p->Y, p->X, p->Z, 0.0f); // 0x004b1e64
                    if (d < closestDist) {
                        closestDist = d;
                        closest = p;
                    }
                }
                }
              }
            }
next_spawn: ;
        }
    }
    return (int)closest;
}
