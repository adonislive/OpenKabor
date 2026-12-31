/* 0x1001d8f0 t3dIsObjectTagTemporary: 1 when an object's tag is temporary (t3dSetObjectTagTemporary 0x1001d620), else 0. Neither the DLL
   nor eqgame calls it. */
#include "Object.h"

int __cdecl t3dIsObjectTagTemporary(T3D_OBJECT* object)   /* 0x1001d8f0 */
{
    switch (object->type) {
    EACH_TAGGED(return (object->flags >> 2) & 1;)
    }
    return 0;
}
