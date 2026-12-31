/* 0x1001da90 t3dShareObject: one user more. Gives 0, or -49858 for a type that doesn't count its users (EACH_SHARED in Object.h has those
   that do). */
#include "Object.h"

int __cdecl t3dShareObject(void* object)   /* 0x1001da90 */
{
    int result = 0;

    switch (((T3D_OBJECT*)object)->type) {
    EACH_SHARED(((T3D_OBJECT*)object)->shareCount++; break;)
    default:
        result = -49858;
        break;
    }
    return result;
}
