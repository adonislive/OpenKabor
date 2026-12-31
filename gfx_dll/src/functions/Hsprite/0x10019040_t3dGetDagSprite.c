/* 0x10019040 t3dGetDagSprite: the sprite that is on a part, of any type; for none, the object that stands for no sprite (type 0). The
   DLL exports the same code as t3dGetWorldTime too. */
#include "Hsprite.h"

T3D_OBJECT* __cdecl t3dGetDagSprite(T3D_DAG* dag)   /* 0x10019040 */
{
    return dag->sprite;
}
