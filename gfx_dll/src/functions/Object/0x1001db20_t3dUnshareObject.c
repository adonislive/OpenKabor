/* 0x1001db20 t3dUnshareObject: one user less. Gives 0, or -49858 for a type that doesn't count its users. */
#include "Object.h"

int __cdecl t3dUnshareObject(void* object)   /* 0x1001db20 */
{
    int result = 0;

    switch (((T3D_OBJECT*)object)->type) {
    EACH_SHARED(((T3D_OBJECT*)object)->shareCount--; break;)
    default:
        result = -49858;
        break;
    }
    return result;
}
