/* 0x1000dbc0 t3dGetActorDefinitionNumLevelsOfDetail: gives how many levels of detail one action has, or 0 when there is no such action. */
#include "Actor.h"

unsigned int __cdecl t3dGetActorDefinitionNumLevelsOfDetail(T3D_ACTORDEFINITION* definition, unsigned int action)   /* 0x1000dbc0 */
{
    if (action >= definition->numActions)
        return 0;
    return definition->actions[action].numLevelsOfDetail;
}
