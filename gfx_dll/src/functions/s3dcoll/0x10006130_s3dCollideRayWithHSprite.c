// COMPILE_FLAGS: /O2
/* 0x10006130 s3dCollideRayWithHSprite: a ray against a hierarchical sprite: its skins, their points put where the actor's parts have
   them, then each part's sprite in the part's own space (a DM sprite's faces, or another hierarchical sprite). 1 if something is hit
   nearer than the ray's nearest hit so far, which then becomes that hit. s3dCollideRayWithRegion 0x10005a40 asks it.
   The DLL's own mistake: a part made by s3dDefineDMSprite2 whose points a track moves is tested where its definition has them, because
   s3dCollideRayWithDynamicDMSprite2 0x10006fa0 doesn't look at the track. For an actor's own sprite s3dCollideRayWithRegion asks
   s3dCollideRayWithDynamicDMSpriteWithTrack2 0x10007430, which does. */
#include "s3dcoll.h"
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Hsprite.h"

int __cdecl s3dReallocateDMSpriteRenderContextPools(CollisionContext* context, S3D_DMSPRITEDEFINITION* mesh);   /* 0x10050c80 */
void __cdecl s3dTransformDMSkinSpriteToWorldSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor,
    T3D_HIERARCHICALSPRITEINSTANCE* hsprite, CollisionContext* context);   /* 0x1004b540 */
void __cdecl s3dTransformDMSkinSpriteToWorldSpace2(S3D_DMSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor,
    T3D_HIERARCHICALSPRITEINSTANCE* hsprite, CollisionContext* context);   /* 0x1004b5f0 */
void __cdecl s3dFillDAGSpaceDMSpriteRay(T3D_DAG* dag, S3D_DMSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor, S3D_COLLRAY_INFO* ray,
    S3D_COLLRAY_INFO* result);   /* 0x10003640 */
int __cdecl s3dCollideRayWithDMSprite(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEINSTANCE* sprite);                /* 0x10006350 */
int __cdecl s3dCollideRayWithDynamicDMSprite(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEINSTANCE* sprite);         /* 0x10006550 */
int __cdecl s3dCollideRayWithDynamicDMSpriteInRC(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEINSTANCE* sprite);     /* 0x10006950 */
int __cdecl s3dCollideRayWithDMSprite2(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEDEFINITION* definition,
    struct S3D_MATERIALPALETTE* palette);   /* 0x10006d40 */
int __cdecl s3dCollideRayWithDynamicDMSprite2(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEINSTANCE* sprite);        /* 0x10006fa0 */
int __cdecl s3dCollideRayWithDynamicDMSpriteInRC2(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEINSTANCE* sprite);    /* 0x10007940 */

/* The compiler copies a shared end into the branches of the first function of a file. This one was not the first in its file, so an empty
   function stands in front of it; the linker leaves it out. */
__inline void notFirst(void) { }
extern void notFirst(void);

int __cdecl s3dCollideRayWithHSprite(S3D_COLLRAY_INFO* ray, T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x10006130 */
{
    int result = 0;
    unsigned int i;
    S3D_COLLRAY_INFO local;
    T3D_DAG* dag;
    T3D_DAG* end;

    for (i = 0; i < sprite->numSkins; i++) {
        S3D_DMSPRITEINSTANCE* skin = (S3D_DMSPRITEINSTANCE*)sprite->skins[i];
        S3D_DMSPRITEDEFINITION* definition = skin->definition;
        T3D_ACTORINSTANCE* saved;

        s3dReallocateDMSpriteRenderContextPools(ray->context, definition);
        if (definition->data) {
            s3dTransformDMSkinSpriteToWorldSpace(skin, actor, sprite, ray->context);
            saved = ray->actor;
            ray->actor = actor;
            if (s3dCollideRayWithDynamicDMSpriteInRC(ray, skin)) {
                result = 1;
                ray->hitSprite = skin;
            }
            ray->actor = saved;
        } else if (definition->data2) {
            s3dTransformDMSkinSpriteToWorldSpace2(skin, actor, sprite, ray->context);
            saved = ray->actor;
            ray->actor = actor;
            if (s3dCollideRayWithDynamicDMSpriteInRC2(ray, skin)) {
                result = 1;
                ray->hitSprite = skin;
            }
            ray->actor = saved;
        }
    }

    dag = sprite->dags;
    end = dag + sprite->numDags;
    for (; dag < end; dag++) {
        T3D_OBJECT* object = dag->sprite;

        if (!object)
            continue;
        if (object->type == 0x48) {
            S3D_DMSPRITEINSTANCE* part = (S3D_DMSPRITEINSTANCE*)object;
            S3D_DMSPRITEDEFINITION* definition;

            s3dFillDAGSpaceDMSpriteRay(dag, part, actor, ray, &local);
            definition = part->definition;
            if (definition->data) {
                if (definition->data->planes && !part->dmTrack) {
                    if (s3dCollideRayWithDMSprite(&local, part)) {
                        ray->hitFraction = local.hitFraction;
                        ray->hitSprite = dag;   /* the part, where the other three give its sprite */
                        ray->hitFace = local.hitFace;
                        result = 1;
                    }
                } else {
                    if (s3dCollideRayWithDynamicDMSprite(&local, part)) {
                        ray->hitFraction = local.hitFraction;
                        ray->hitSprite = part;
                        ray->hitFace = local.hitFace;
                        result = 1;
                    }
                }
            } else if (definition->data2) {
                if (definition->data2->planes && !part->dmTrack) {
                    if (s3dCollideRayWithDMSprite2(&local, definition, part->materialPalette)) {
                        ray->hitFraction = local.hitFraction;
                        ray->hitSprite = part;
                        ray->hitFace = local.hitFace;
                        result = 1;
                    }
                } else {
                    if (s3dCollideRayWithDynamicDMSprite2(&local, part)) {
                        ray->hitFraction = local.hitFraction;
                        ray->hitSprite = part;
                        ray->hitFace = local.hitFace;
                        result = 1;
                    }
                }
            }
        } else if (dag->sprite->type == 0x14) {
            if (s3dCollideRayWithHSprite(ray, actor, (T3D_HIERARCHICALSPRITEINSTANCE*)object))
                result = 1;
        }
    }
    return result;
}
