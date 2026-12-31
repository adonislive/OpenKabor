#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // t3dGetActorCollisionVolume, t3dGetActorUserData
// 0x004b38da FloorActorFilter
// Mac (__Z16FloorActorFilterP20T3D_tagACTORINSTANCEPm) and PPC (FloorActorFilter__FP20T3D_tagACTORINSTANCEPUl) name it, a free
// function of two arguments; ours was IsActorCollidable. It is the actor filter GetFloorHeight 0x004b395c and
// GetPlayerFloorHeight 0x004b3a84 pass together with CollsnCallbackForFloor 0x004b36ba, Mac's floor pair (a free function, not
// a CDisplay member).
int __cdecl FloorActorFilter(int actorId, int playerData) {   // 0x004b38da
    int* collVol = (int*)t3dGetActorCollisionVolume(actorId);   // 0x007f99b0
    int actorType = t3dGetActorUserData(actorId);   // 0x007f99d0
    if ((unsigned)actorType > 0x10) {
        switch (*(unsigned char*)actorType) {
        case 1:
            return 0;
        case 3:
            if (playerData && actorId == (int)((EQPlayer*)playerData)->ActorInfo->ActorInstance)
                return 0;
            break;
        }
    }
    if (collVol == 0 || *collVol == 0x2e)
        return 1;
    return 0;
}
