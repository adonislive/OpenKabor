/* 0x1001a7d0 t3dUpdateBoundPointLight: moves a point light to where the thing that it goes with is now, and works out which regions it shines
   in, unless these are fixed. One that never moves stays where it is. Gives 0. */
#include "Lightapi.h"
#include "Dmsprite.h"

int __cdecl _t3dComputeObjectToWorldCoefficients(T3D_ACTORINSTANCE* actor, float scale, T3D_LOCATION* location);    /* 0x10047820 */
int __cdecl t3dHierarchicalSpriteUpdateAllTransformations(void* sprite, T3D_WORLD* world, T3D_ACTORINSTANCE* actor);  /* 0x10044790 */

int __cdecl t3dUpdateBoundPointLight(T3D_WORLD* world, T3D_POINTLIGHT* light)   /* 0x1001a7d0 */
{
    float m00, m01, m02, m10, m11, m12, m20, m21, m22;
    float positionX, positionY, positionZ;
    float x, y, z;
    T3D_XYZ place;

    if (light->boundActor)
        _t3dComputeObjectToWorldCoefficients(light->boundActor, light->boundActor->scaleFactor, &light->boundActor->location);
    if (!light->boundDag) {
        m00 = light->boundActor->objectToWorld[0][0];
        m01 = light->boundActor->objectToWorld[0][1];
        m02 = light->boundActor->objectToWorld[0][2];
        m10 = light->boundActor->objectToWorld[1][0];
        m11 = light->boundActor->objectToWorld[1][1];
        m12 = light->boundActor->objectToWorld[1][2];
        m20 = light->boundActor->objectToWorld[2][0];
        m21 = light->boundActor->objectToWorld[2][1];
        m22 = light->boundActor->objectToWorld[2][2];
        positionX = light->boundActor->location.position.x;
        positionY = light->boundActor->location.position.y;
        positionZ = light->boundActor->location.position.z;
    } else {
        t3dHierarchicalSpriteUpdateAllTransformations(light->boundDag->hierarchicalSprite, world, light->boundActor);
        m00 = light->boundDag->objectToWorld[0][0];
        m01 = light->boundDag->objectToWorld[0][1];
        m02 = light->boundDag->objectToWorld[0][2];
        m10 = light->boundDag->objectToWorld[1][0];
        m11 = light->boundDag->objectToWorld[1][1];
        m12 = light->boundDag->objectToWorld[1][2];
        m20 = light->boundDag->objectToWorld[2][0];
        m21 = light->boundDag->objectToWorld[2][1];
        m22 = light->boundDag->objectToWorld[2][2];
        positionX = light->boundDag->position.x;
        positionY = light->boundDag->position.y;
        positionZ = light->boundDag->position.z;
    }
    if (!light->boundDMSprite) {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    } else if (light->boundDMSprite->definition->data) {
        x = light->boundDMSprite->definition->data->lightOffset.x + light->boundDMSprite->centerOffset.x;
        y = light->boundDMSprite->definition->data->lightOffset.y + light->boundDMSprite->centerOffset.y;
        z = light->boundDMSprite->definition->data->lightOffset.z + light->boundDMSprite->centerOffset.z;
    } else {
        x = light->boundDMSprite->definition->data2->lightOffset.x + light->boundDMSprite->centerOffset.x;
        y = light->boundDMSprite->definition->data2->lightOffset.y + light->boundDMSprite->centerOffset.y;
        z = light->boundDMSprite->definition->data2->lightOffset.z + light->boundDMSprite->centerOffset.z;
    }
    place.x = x * m00 + y * m10 + z * m20 + positionX;
    place.y = x * m01 + y * m11 + z * m21 + positionY;
    place.z = x * m02 + y * m12 + z * m22 + positionZ;
    if (!(light->flags & 0x80000000)) {
        light->position = place;
        if (!(light->flags & 0x40000000))
            _t3dUpdateLitRegions(world, light);
    }
    return 0;
}
