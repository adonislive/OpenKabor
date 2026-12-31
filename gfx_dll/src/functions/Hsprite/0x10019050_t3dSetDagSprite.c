/* 0x10019050 t3dSetDagSprite: puts another sprite on a part, or none (0). The old one has one user less, but is not freed; the new one
   has one more. A hierarchical sprite gets what the part hangs on as its parentDag. Does nothing for a null part. */
#include "Hsprite.h"

void __cdecl t3dSetDagSprite(T3D_DAG* dag, T3D_OBJECT* sprite)   /* 0x10019050 */
{
    if (dag) {
        if (dag->sprite && dag->sprite->type) {
            t3dUnshareObject(dag->sprite);
            if (dag->sprite->type == 0x14)
                ((T3D_HIERARCHICALSPRITEINSTANCE*)dag->sprite)->parentDag = 0;
        }
        if (sprite) {
            dag->sprite = sprite;
            if (dag->sprite->type) {
                t3dShareObject(dag->sprite);
                if (dag->sprite->type == 0x14)
                    ((T3D_HIERARCHICALSPRITEINSTANCE*)dag->sprite)->parentDag = dag->parent;
            }
        } else
            dag->sprite = (T3D_OBJECT*)&t3dgnNullDataType;   /* 0x10a47ed0 */
    }
}
