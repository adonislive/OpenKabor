/* 0x1004ac80 s3dGetActorScaledAmbient (exported): an actor's ambient light, 0 to 1. Kept in the actor (scaledAmbient) and found
   again only after it moved (flag 0x08000000): a ray goes from its position 400 down. It can hit the zone and the actors that are DM sprites
   with a DM RGB track (s3dGetActorScaledAmbientActorFilter 0x1004ac50), on faces that are drawn filled
   (t3dComputeLinearParticleCollisionRenderMethodFilter_T3D 0x1005c6e0). The light is the mean of the fourth color bytes of the three points of
   the face hit: from the hit actor's DM RGB track, the hit sprite's, or the definition's own colors (or, for one made by
   s3dDefineDMSprite2, its points' colors). Nothing hit, or nothing with such colors: 1.
   It matches only with the hit actor's sum and the definition's sum written apart from the shared one (one shared sum for all
   three gives other registers), and with the first path's face found through definition->data again, not through data. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Raycoll.h"
}

extern "C" {
int __cdecl s3dGetActorScaledAmbientActorFilter(T3D_ACTORINSTANCE* actor, unsigned long* data);   /* 0x1004ac50 */
int __cdecl t3dComputeLinearParticleCollisionRenderMethodFilter_T3D(T3D_ACTORINSTANCE* actor, unsigned long method, unsigned long* data);   /* 0x1005c6e0 */
int __cdecl s3dCollideRaySegmentWithWorld(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_XYZ* start,
    T3D_XYZ* end, int stopFlags, int testAllFaces, int (__cdecl *actorFilter)(T3D_ACTORINSTANCE* actor, unsigned long* data),
    int (__cdecl *renderMethodFilter)(T3D_ACTORINSTANCE* actor, unsigned long method, unsigned long* data),
    unsigned long* data, S3D_RAYCOLLISION* collision);                                          /* 0x10005420 */
}

extern "C" float s3dGetActorScaledAmbient(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor)
{
    T3D_ACTORINSTANCE* hit = NULL;
    T3D_XYZ end;
    S3D_RAYCOLLISION collision;
    T3D_OBJECT* object;
    S3D_DMSPRITEINSTANCE* sprite;
    S3D_DMSPRITEDEFINITION* definition;
    DMSpriteData* data;
    DMSpriteData2* data2;
    S3D_DMFACE* face;
    S3D_DMFACE2* face2;
    DMRGBTrack* track;
    T3D_RGB* colors;
    S3D_PVERTEX2* points;
    unsigned int p0, p1, p2;            /* the three points of the face that was hit */

    if (!(actor->flags & 0x8000000))    /* it has not moved */
        return actor->scaledAmbient;
    end.x = actor->location.position.x;
    end.y = actor->location.position.y;
    end.z = actor->location.position.z - 400.0f;
    if (s3dCollideRaySegmentWithWorld(world, context, &actor->location.position, &end, 0, 1, s3dGetActorScaledAmbientActorFilter,
            t3dComputeLinearParticleCollisionRenderMethodFilter_T3D, 0, &collision)) {
        object = (T3D_OBJECT*)collision.sprite;
        if (object->type == 0x48) {
            sprite = (S3D_DMSPRITEINSTANCE*)object;
            definition = sprite->definition;
        } else if (object->type == 0x47) {
            definition = (S3D_DMSPRITEDEFINITION*)object;
            sprite = NULL;
        } else
            goto none;
        if (collision.actor->type == 0x18)
            hit = collision.actor;
        data = definition->data;
        if (data) {
            face = &definition->data->faces[collision.face];
            p0 = face->vertices[0];
            p1 = face->vertices[1];
            p2 = face->vertices[2];
            if (hit && (track = (DMRGBTrack*)hit->dmrgbTrack) != NULL && (track->definition->flags & 0x800000)) {
                colors = (T3D_RGB*)track->definition->frames[track->timing.currentFrame];
                actor->scaledAmbient = (_t3dgGlobals.colorToFloat[colors[p2].a] + _t3dgGlobals.colorToFloat[colors[p1].a]
                    + _t3dgGlobals.colorToFloat[colors[p0].a]) * 0.333333f;
                goto done;
            } else if (sprite && (track = sprite->dmRGBTrack) != NULL && (track->definition->flags & 0x800000))
                colors = (T3D_RGB*)track->definition->frames[track->timing.currentFrame];
            else {
                if (!data->numRGBColors || !(definition->flags & 0x200000))
                    goto none;
                colors = (T3D_RGB*)data->rgbColors;
                actor->scaledAmbient = (_t3dgGlobals.colorToFloat[colors[p2].a] + _t3dgGlobals.colorToFloat[colors[p1].a]
                    + _t3dgGlobals.colorToFloat[colors[p0].a]) * 0.333333f;
                goto done;
            }
            actor->scaledAmbient = (_t3dgGlobals.colorToFloat[colors[p2].a] + _t3dgGlobals.colorToFloat[colors[p1].a]
                + _t3dgGlobals.colorToFloat[colors[p0].a]) * 0.333333f;
        } else if ((data2 = definition->data2) != NULL) {
            face2 = &data2->faces[collision.face];
            p0 = face2->vertices[0];
            p1 = face2->vertices[1];
            p2 = face2->vertices[2];
            if (hit && (track = (DMRGBTrack*)hit->dmrgbTrack) != NULL && (track->definition->flags & 0x800000)) {
                colors = (T3D_RGB*)track->definition->frames[track->timing.currentFrame];
                actor->scaledAmbient = (_t3dgGlobals.colorToFloat[colors[p2].a] + _t3dgGlobals.colorToFloat[colors[p1].a]
                    + _t3dgGlobals.colorToFloat[colors[p0].a]) * 0.333333f;
            } else if (sprite && (track = sprite->dmRGBTrack) != NULL && (track->definition->flags & 0x800000)) {
                colors = (T3D_RGB*)track->definition->frames[track->timing.currentFrame];
                actor->scaledAmbient = (_t3dgGlobals.colorToFloat[colors[p2].a] + _t3dgGlobals.colorToFloat[colors[p1].a]
                    + _t3dgGlobals.colorToFloat[colors[p0].a]) * 0.333333f;
            } else if (definition && data2->numRGBColors && (definition->flags & 0x200000)) {
                points = data2->vertices;
                actor->scaledAmbient = (_t3dgGlobals.colorToFloat[points[p2].alpha] + _t3dgGlobals.colorToFloat[points[p1].alpha]
                    + _t3dgGlobals.colorToFloat[points[p0].alpha]) * 0.333333f;
            } else
                goto none;
        }
    } else {
none:
        actor->scaledAmbient = 1.0f;
    }
done:
    actor->flags &= ~0x8000000;
    return actor->scaledAmbient;
}
