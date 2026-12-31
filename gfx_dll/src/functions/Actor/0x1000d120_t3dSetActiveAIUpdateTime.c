/* 0x1000d120 t3dSetActiveAIUpdateTime: sets the time between two calls of an object's active AI, in milliseconds. Gives 0, or -49858 when
   the object has no active AI. */
#include "Actor.h"

int __cdecl t3dSetActiveAIUpdateTime(T3D_OBJECT* object, unsigned int time)   /* 0x1000d120 */
{
    int result = 0;
    ActiveAI* node;

    switch (object->type) {
    case 0x18:
        node = ((T3D_ACTORINSTANCE*)object)->activeAI;
        break;
    case 0x19:
        node = ((T3D_REGION*)object)->activeAI;
        break;
    case 0x44:
        node = ((Zone*)object)->activeAI;
        break;
    case 0x3a:
        node = ((T3D_WORLD*)object)->activeAI;
        break;
    default:
        node = 0;
        break;
    }
    if (node)
        node->updateInterval = time;
    else
        result = -49858;
    return result;
}
