/* 0x10016690 _t3dHierarchicalSpriteUpdate: moves all parts of a hierarchical sprite on to the time `now` (milliseconds) and works out
   their places in the sprite (_t3dHierarchicalSpriteProcessDags 0x10016730). _t3dHierarchicalSpriteBuildTransforms 0x10043b90 then puts
   them into the world. Does nothing for a null sprite. */
#include "Hsprite.h"

void __cdecl _t3dHierarchicalSpriteUpdate(T3D_HIERARCHICALSPRITEINSTANCE* sprite, unsigned int now)   /* 0x10016690 */
{
    T3D_XYZ place;
    T3D_QUATERNION rotation;

    if (sprite) {
        rotation.w = 1.0f;
        rotation.x = 0.0f;
        rotation.y = 0.0f;
        rotation.z = 0.0f;
        place.x = 0.0f;
        place.y = 0.0f;
        place.z = 0.0f;
        _t3dHierarchicalSpriteProcessDags(sprite->dags, place, rotation, 1.0f, now, sprite->userFrameControl);
    }
}
