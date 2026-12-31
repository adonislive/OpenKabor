/* 0x1001d980 t3dIsObjectEntryTemporary: 1 when an object's entry in the dictionary is temporary (t3dSetObjectEntryTemporary 0x1001d740; a
   temporary tag makes it so too), else 0. Neither the DLL nor eqgame calls it. */
#include "Object.h"

int __cdecl t3dIsObjectEntryTemporary(T3D_OBJECT* object)   /* 0x1001d980 */
{
    switch (object->type) {
    EACH_TAGGED(return (object->flags >> 1) & 1;)
    }
    return 0;
}
