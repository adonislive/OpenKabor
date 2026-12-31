#include "EQGfx_Dx8.h"   // t3dHierarchicalSpriteUpdateAllTransformations, t3dGetCurrentDagObjectToWorldTransform
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004b360b CDisplay_GetDagCoords
// Mac (__ZN8CDisplay12GetDagCoordsEP8EQPlayerP7T3D_DAGP6_EQLOC) and PPC (GetDagCoords__8CDisplayFP8EQPlayerP7T3D_DAGP6_EQLOC)
// name it, with the same three arguments (the player, a dag of its model, the position out); ours was GetActorWorldPosition.
// It updates the model's transforms, then writes that dag's world position and returns 1 (0 when something is missing).

#pragma optimize("y", off)
// 0x004b360b
char CDisplay::GetDagCoords(EQPlayer* entity, int dag, float* posOut) {
    char transform[36];
    float pos[3];
    if (entity) {
        EQPMInfo* actor = entity->ActorInfo;
        int modelInfo = (int)actor->ModelInfo;
        if (modelInfo) {
            if (World) {
                int actorInstance = (int)actor->ActorInstance;
                if (actorInstance) {
                    if (dag) {
                        t3dHierarchicalSpriteUpdateAllTransformations(modelInfo, World, actorInstance);   // 0x007f9a5c
                        t3dGetCurrentDagObjectToWorldTransform(dag, transform, pos);   // 0x007f99f0
                        posOut[0] = pos[0];
                        posOut[1] = pos[1];
                        posOut[2] = pos[2];
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
#pragma optimize("y", on)
