/* 0x1001d380 t3dGetObjectTagLength: how many letters an object's tag has; 0 without a tag and for a type that has none. Neither the DLL
   nor eqgame calls it. */
#include "Object.h"

unsigned int __cdecl t3dGetObjectTagLength(T3D_OBJECT* object)   /* 0x1001d380 */
{
    char* tag;

    switch (object->type) {
    case 0x3b:
        tag = object->numberOrTag;
        break;
    EACH_TAGGED(tag = object->tag; break;)
    default:
        return 0;
    }
    return tag ? strlen(tag) : 0;
}
