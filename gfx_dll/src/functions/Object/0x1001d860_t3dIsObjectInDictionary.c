/* 0x1001d860 t3dIsObjectInDictionary: 1 when an object's tag is in the world's dictionary, else 0. Neither the DLL nor eqgame calls it. */
#include "Object.h"

int __cdecl t3dIsObjectInDictionary(T3D_OBJECT* object)   /* 0x1001d860 */
{
    switch (object->type) {
    EACH_TAGGED(return object->flags & 1;)
    }
    return 0;
}
