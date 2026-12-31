/* 0x1001d420 t3dGetObjectTag: copies an object's tag to buffer, or an empty string when it has none. How much room buffer has is not
   asked: it takes t3dGetObjectTagLength 0x1001d380 + 1 bytes. Gives 0, or -49858 for no object (0) and for a type that has no tag. */
#include "Object.h"

int __cdecl t3dGetObjectTag(T3D_OBJECT* object, char* buffer)   /* 0x1001d420 */
{
    char* tag;
    int result = 0;

    if (object) {
        switch (object->type) {
        EACH_TAGGED(tag = object->tag; break;)
        case 0x3b:
            tag = object->numberOrTag;
            break;
        default:
            result = -49858;
            tag = 0;
            break;
        }
    } else {
        result = -49858;
        tag = 0;
    }
    if (!tag)
        *buffer = 0;
    else
        strcpy(buffer, tag);
    return result;
}
