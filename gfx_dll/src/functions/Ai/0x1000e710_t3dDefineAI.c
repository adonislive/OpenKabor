/* 0x1000e710 t3dDefineAI: makes an AI: a callback with a tag in the world's dictionary, by which an actor definition in a world file names
   the callback it wants (0x1002d930, 0x1003dd70). If the tag is there already, the AI it stands for is given back unchanged, with the
   callback it has. 0 only when the tag stands for something else. */
#include "Ai.h"

AI* __cdecl t3dDefineAI(T3D_WORLD* world, const char* tag, AICallback callback)   /* 0x1000e710 */
{
    AI* ai;

    ai = (AI*)t3dGetPointerFromDictionary(world, tag);
    if (ai) {
        if (ai->type != 0x1a)
            ai = 0;
        return ai;
    }
    ai = (AI*)t3dAllocateMemory(sizeof(AI));
    if (ai) {
        ai->type = 0x1a;
        ai->flags = 0;
        ai->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!ai->tag) {
            t3dFreeMemory(ai);
            return 0;
        }
        strcpy(ai->tag, tag);
        ai->callback = callback;
        if (_t3dAddItemToList(world, ai)) {
            t3dFreeMemory(ai->tag);
            t3dFreeMemory(ai);
            return 0;
        }
        if (t3dAddEntryToDictionary(world, ai)) {
            _t3dRemoveItemFromList(world, ai);
            t3dFreeMemory(ai->tag);
            t3dFreeMemory(ai);
            return 0;
        }
    }
    return ai;
}
