/* 0x10044510 _t3dPaintHSprite: draws a hierarchical sprite: its skins, then what hangs on each of its parts: a DM sprite, another
   hierarchical sprite, or a string sprite (the actor's name, above the part). A particle cloud on a part is not drawn here, and any other
   kind stops at DebugBreak. Gives what the last skin, mesh or name gave (1 without any); -9476 when a skin fails, or the number below 0
   of the part that failed, and stops there. What another hierarchical sprite on a part gives is not looked at. The name, the arguments
   and their order are as in the Mac client. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Hsprite.h"
}

extern "C" {
extern int bSetSpriteClipFlags;                    /* 0x100f63ec: 1: the view's planes are in use */
int s3dPaintDAGDMSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor,
    S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag);                                         /* 0x10047d00 */
int s3dPaintDAGDMSprite2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor,
    S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag);                                         /* 0x100480f0 */
int s3dPaintSkinDMSprite(S3D_DMSPRITEINSTANCE* sprite, T3D_WORLD* world, T3D_RENDERCONTEXT* context,
    T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* hsprite);                          /* 0x1004a6a0 */
int s3dPaintSkinDMSprite2(S3D_DMSPRITEINSTANCE* sprite, T3D_WORLD* world, T3D_RENDERCONTEXT* context,
    T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* hsprite);                          /* 0x1004a940 */
}

int _t3dPaintHSprite(T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context, T3D_WORLD* world)
{
    int result = 1;
    unsigned int i;
    S3D_DMSPRITEINSTANCE* skin;
    T3D_DAG* dag;
    T3D_DAG* end;
    T3D_OBJECT* object;

    for (i = 0; i < sprite->numSkins; i++) {
        skin = (S3D_DMSPRITEINSTANCE*)sprite->skins[i];
        context->sprite = (T3D_HIERARCHICALSPRITEINSTANCE*)skin;
        context->cameraPosition.x = -context->minusCameraX;
        context->cameraPosition.y = -context->minusCameraY;
        context->cameraPosition.z = -context->minusCameraZ;
        if (skin->definition->data)
            result = s3dPaintSkinDMSprite(skin, world, context, actor, sprite);
        else
            result = s3dPaintSkinDMSprite2(skin, world, context, actor, sprite);
        if (bSetSpriteClipFlags)   /* 0x100f63ec */
            context->clipFlags = context->regionClipFlags;
        if (result < 0)
            return -9476;
    }
    dag = sprite->dags;
    end = dag + sprite->numDags;
    for (; dag < end; dag++) {
        object = dag->sprite;
        switch (object->type) {
        case 0:
        case 0x4d:
            break;
        case 0x14:
            _t3dPaintHSprite(actor, (T3D_HIERARCHICALSPRITEINSTANCE*)object, context, world);
            break;
        case 0x51:
            context->sprite = (T3D_HIERARCHICALSPRITEINSTANCE*)object;
            /* how high the name stands goes by the tag of the part it hangs on. eqgame (0x004aebae) looks that part up by the model's
               three letters and HEHEAD_DAG for the models of Luclin, so that tag[5] is an H, else HEAD_POINT_DAG or HE_DAG. The models
               whose letters begin with OG get a value of their own */
            if (actor) {
                if (dag->tag[5] == 'H') {
                    if (dag->tag[0] == 'O' && dag->tag[1] == 'G')
                        result = s3dPaintStringSprite((T3DPlacement*)dag->objectToWorld, context, actor->scaleFactor * 1.2f);
                    else
                        result = s3dPaintStringSprite((T3DPlacement*)dag->objectToWorld, context, actor->scaleFactor * 1.1f);
                } else
                    result = s3dPaintStringSprite((T3DPlacement*)dag->objectToWorld, context, actor->scaleFactor * 0.55f);
            } else {
                if (dag->tag[0] == 'O' && dag->tag[1] == 'G' && dag->tag[5] == 'H')
                    result = s3dPaintStringSprite((T3DPlacement*)dag->objectToWorld, context, 1.0f);
                else
                    result = s3dPaintStringSprite((T3DPlacement*)dag->objectToWorld, context, 0.0f);
            }
            if (bSetSpriteClipFlags)   /* 0x100f63ec */
                context->clipFlags = context->regionClipFlags;
            if (result < 0)
                return result;
            context->sprite = (T3D_HIERARCHICALSPRITEINSTANCE*)sprite;
            break;
        case 0x48:
            if (((S3D_DMSPRITEINSTANCE*)object)->definition->data)
                result = s3dPaintDAGDMSprite(world, context, actor, (S3D_DMSPRITEINSTANCE*)object, dag);
            else
                result = s3dPaintDAGDMSprite2(world, context, actor, (S3D_DMSPRITEINSTANCE*)object, dag);
            if (bSetSpriteClipFlags)   /* 0x100f63ec */
                context->clipFlags = context->regionClipFlags;
            if (result < 0)
                return result;
            break;
        default:
            DebugBreak();
            break;
        }
    }
    return result;
}
