/* 0x1003e290 newSkyRegionRenderInfo: makes the record of how a sky region is drawn (type 0x28): its actions with their levels of
   detail, the current action, its surfaces, the ambient light it shares, which then has one user more, and its fog distance. The
   memory is not tested. Named as in the PPC client, createGraphicsObject here before. */
#include "T3dparse.h"
#include "Region.h"

int __cdecl t3dShareObject(void* object);       /* 0x1001da90 */

SkyRegionRenderInfo* __cdecl newSkyRegionRenderInfo(List* actions, int currentAction, List* surfaces, T3D_LIGHTINSTANCE* light,
                                                   float fogDistance)   /* 0x1003e290 */
{
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)t3dAllocateMemory(sizeof(SkyRegionRenderInfo));

    sky->type = 0x28;
    sky->ambientLight = light;
    if (light)
        t3dShareObject(light);
    sky->numActions = actions->length;
    sky->actions = (ActorAction*)actions->items;
    sky->currentAction = currentAction;
    sky->numRenderInfos = surfaces->length;
    sky->renderInfos = (T3D_RENDERINFO*)surfaces->items;
    sky->field_1C = -1;
    sky->fogDistance = fogDistance;
    return sky;
}
