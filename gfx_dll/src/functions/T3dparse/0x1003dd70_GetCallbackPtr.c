/* 0x1003dd70 GetCallbackPtr: the callback of the AI with this tag (t3dDefineAI made it), 0 without one. That what has the tag is an AI is not
   tested. Named as in the PPC client, getDictionaryValueByKey here before. */
#include "T3dparse.h"
#include "Ai.h"

void* __cdecl GetCallbackPtr(T3D_WORLD* world, const char* tag)   /* 0x1003dd70 */
{
    AI* ai = (AI*)t3dGetPointerFromDictionary(world, tag);

    if (!ai)
        return NULL;
    return (void*)ai->callback;
}
