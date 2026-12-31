/* 0x1001da10 t3dGetObjectNumShares: how many use an object; 0 for a type that doesn't count them (EACH_SHARED in Object.h has those that
   do). */
#include "Object.h"

int __cdecl t3dGetObjectNumShares(T3D_OBJECT* object)   /* 0x1001da10 */
{
    switch (object->type) {
    EACH_SHARED(return object->shareCount;)
    }
    return 0;
}
