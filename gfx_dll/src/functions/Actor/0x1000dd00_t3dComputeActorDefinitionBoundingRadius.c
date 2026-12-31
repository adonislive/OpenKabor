/* 0x1000dd00 _t3dComputeActorDefinitionBoundingRadius: puts into result the radius of the sphere round the actor that stands for the definition:
   the smallest that holds each of its sprites (at its center offset), the collision volume of the first level of each action, and the actor's
   own collision volume. Sprites that are blits, strings or particle clouds are left out. Gives 0, -1 without a definition, or -49858 for a
   sprite or a volume of an unknown type (a simple sprite is one here, and so is a sphylinder, 0x2c or 0x2d); result is not set then.
   The order in which the squares of the XYZ sphere (0x2b) are added comes from xyzSphere being a pointer of its own and from how often
   the fields are read: with a local in place of the sum that is written out twice, the order changes.
     The registers of the first loop need the mesh's form read before the offset is set, here by setting it in both branches. */
#include "Actor.h"
#include "Polyhdrn.h"
#include "Sprite.h"

int __cdecl _t3dComputeActorDefinitionBoundingRadius(T3D_ACTORDEFINITION* definition, float* result)   /* 0x1000dd00 */
{
    float largest = 0.0f;
    T3D_ACTORINSTANCE* actor;
    unsigned int count;
    unsigned int i;
    Sprite2D* sprite2D;
    Sprite3D* sprite3D;
    S3D_DMSPRITEINSTANCE* dmSprite;
    CompositeSprite* composite;
    T3D_HIERARCHICALSPRITEINSTANCE* hierarchical;
    T3D_XYZ* offset;
    Volume* volume;
    Sphere* sphere;
    T3D_XYZSPHERE* xyzSphere;
    T3D_SPHERELISTINSTANCE* sphereList;
    T3D_POLYHEDRONINSTANCE* polyhedron;
    float radius;
    float total;
    ActorAction* actions;

    if (!definition)
        return -1;
    count = definition->numSprites;
    actor = definition->defaultInstance;
    for (i = 0; i < count; i++) {
        switch (actor->sprites[i]->type) {
        case 0xa:
            sprite2D = (Sprite2D*)actor->sprites[i];
            offset = &sprite2D->centerOffset;
            radius = sprite2D->definition->boundingRadius;
            break;
        case 0xc:
            sprite3D = (Sprite3D*)actor->sprites[i];
            offset = &sprite3D->centerOffset;
            radius = sprite3D->definition->boundingRadius;
            break;
        case 0x48:
            dmSprite = (S3D_DMSPRITEINSTANCE*)actor->sprites[i];
            if (dmSprite->definition->data) {
                offset = &dmSprite->centerOffset;
                radius = dmSprite->definition->data->boundingRadius;
            } else {
                offset = &dmSprite->centerOffset;
                radius = dmSprite->definition->data2->boundingRadius;
            }
            break;
        case 0x12:
            composite = (CompositeSprite*)actor->sprites[i];
            offset = &composite->centerOffset;
            radius = composite->definition->boundingRadius;
            break;
        case 0x14:
            hierarchical = (T3D_HIERARCHICALSPRITEINSTANCE*)actor->sprites[i];
            offset = &hierarchical->centerOffset;
            radius = hierarchical->definition->boundingRadius;
            break;
        case 0:
        case 8:
        case 0x4c:
        case 0x51:
            continue;
        default:
            return -49858;
        }
        if (offset) {
            if (offset->x * offset->x + offset->y * offset->y + offset->z * offset->z == 0.0f)
                total = radius;
            else
                total = t3dFloatSqrt(offset->x * offset->x + offset->y * offset->y + offset->z * offset->z) + radius;
            if (total > largest)
                largest = total;
        }
    }
    count = definition->numActions;
    actions = definition->actions;
    for (i = 0; i < count; i++) {
        switch (actor->sprites[actions[i].levelsOfDetail->spriteIndex]->type) {
        case 0xa:
            sprite2D = (Sprite2D*)actor->sprites[actions[i].levelsOfDetail->spriteIndex];
            offset = &sprite2D->centerOffset;
            volume = sprite2D->collisionVolume;
            break;
        case 0xc:
            sprite3D = (Sprite3D*)actor->sprites[actions[i].levelsOfDetail->spriteIndex];
            offset = &sprite3D->centerOffset;
            volume = sprite3D->collisionVolume;
            break;
        case 0x48:
            dmSprite = (S3D_DMSPRITEINSTANCE*)actor->sprites[actions[i].levelsOfDetail->spriteIndex];
            volume = dmSprite->collisionVolume;
            offset = &dmSprite->centerOffset;
            break;
        case 0x12:
            composite = (CompositeSprite*)actor->sprites[actions[i].levelsOfDetail->spriteIndex];
            offset = &composite->centerOffset;
            volume = composite->collisionVolume;
            break;
        case 0x14:
            hierarchical = (T3D_HIERARCHICALSPRITEINSTANCE*)actor->sprites[actions[i].levelsOfDetail->spriteIndex];
            offset = &hierarchical->centerOffset;
            volume = hierarchical->collisionVolume;
            break;
        case 0:
        case 8:
        case 0x4c:
        case 0x51:
            continue;
        default:
            return -49858;
        }
        if (volume) {
            switch (volume->type) {
            case 0x2a:
                sphere = (Sphere*)volume;
                radius = sphere->radius;
                break;
            case 0x2b:
                xyzSphere = (T3D_XYZSPHERE*)volume;
                radius = t3dFloatSqrt(xyzSphere->center.x * xyzSphere->center.x
                    + xyzSphere->center.y * xyzSphere->center.y
                    + xyzSphere->center.z * xyzSphere->center.z)
                    + xyzSphere->radius;
                break;
            case 4:
                sphereList = (T3D_SPHERELISTINSTANCE*)volume;
                radius = sphereList->definition->boundingRadius * sphereList->scaleFactor;
                break;
            case 2:
                polyhedron = (T3D_POLYHEDRONINSTANCE*)volume;
                radius = polyhedron->definition->boundingRadius * polyhedron->scaleFactor;
                break;
            case 0:
            case 0x52:
            case 0x54:
                continue;
            default:
                return -49858;
            }
            if (radius > 0.0f) {
                if (offset->x * offset->x + offset->y * offset->y + offset->z * offset->z == 0.0f)
                    total = radius;
                else
                    total = t3dFloatSqrt(offset->x * offset->x + offset->y * offset->y + offset->z * offset->z) + radius;
                if (total > largest)
                    largest = total;
            }
        }
    }
    volume = actor->collisionVolume;
    if (volume) {
        switch (volume->type) {
        case 0:
        case 0x2e:
        case 0x52:
        case 0x54:
            total = 0.0f;
            break;
        case 0x2a:
            sphere = (Sphere*)volume;
            total = sphere->radius;
            break;
        case 0x2b:
            xyzSphere = (T3D_XYZSPHERE*)volume;
            total = t3dFloatSqrt(xyzSphere->center.x * xyzSphere->center.x
                + xyzSphere->center.y * xyzSphere->center.y
                + xyzSphere->center.z * xyzSphere->center.z)
                + xyzSphere->radius;
            break;
        case 4:
            sphereList = (T3D_SPHERELISTINSTANCE*)volume;
            total = sphereList->definition->boundingRadius * sphereList->scaleFactor;
            break;
        case 2:
            polyhedron = (T3D_POLYHEDRONINSTANCE*)volume;
            total = polyhedron->definition->boundingRadius * polyhedron->scaleFactor;
            break;
        default:
            return -49858;
        }
        if (total > largest)
            largest = total;
    }
    *result = largest;
    return 0;
}
