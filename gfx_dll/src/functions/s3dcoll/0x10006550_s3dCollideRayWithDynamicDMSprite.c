// COMPILE_FLAGS: /O2
/* 0x10006550 s3dCollideRayWithDynamicDMSprite: a ray against the faces of a DM sprite whose definition s3dDefineDMSprite made and whose
   points its track moves (s3dCollideRayWithHSprite 0x10006130 and s3dCollideRayWithRegion 0x10005a40 ask it): as
   s3dCollideRayWithDynamicDMSpriteInRC 0x10006950, with the points of the track's frame now, or the definition's own if it has no track.
   Each face's plane is worked out from its points, and so is whether the hit lies inside its three edges. The nearest face it crosses
   from the front (or, if its material is two-sided, from the back) nearer than the nearest hit so far becomes the nearest hit, with its
   number plus 1; 1 if one did. Faces whose render method the ray's filter refuses, and faces left out at this detail (flag 0x01) or
   passable (0x10) unless the ray asks for them, are left out. */
#include "Dmsprite.h"
#include "Materapi.h"
#include "s3dcoll.h"

void __cdecl s3dUpdateDMSpriteTiming(S3D_DMSPRITEINSTANCE* sprite, unsigned int now);   /* 0x100155f0 */

int __cdecl s3dCollideRayWithDynamicDMSprite(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEINSTANCE* sprite)   /* 0x10006550 */
{
    int result = 0;
    S3D_DMSPRITEDEFINITION* definition = sprite->definition;
    S3D_DMFACE* face;
    S3D_DMFACE* end;
    int index;
    unsigned int method;
    MaterialDefinition* material;
    T3D_XYZ *points, *a, *b, *c;
    T3D_XYZ ab, bc, ca, normal, hit, cross;
    float distance, toStart, toEnd, fraction;

    if (!sprite->dmTrack) {
        points = definition->data->vertices;
    } else {
        s3dUpdateDMSpriteTiming(sprite, ray->context->time);
        points = sprite->dmTrack->definition->data->frames[sprite->dmTrack->timing.currentFrame];
    }
    face = definition->data->faces;
    end = definition->data->faces + definition->data->numFaces;
    if (face < end) {
        index = 1;
        do {
            if (ray->testAllFaces == 1 || !(face->flags & 0x11)) {
                material = sprite->materialPalette->entries[face->material];
                method = material->renderMethod;
                if (method & 0x80000000)
                    method = ray->context->userDefinedRenderMethods[method & 0x7fffffff];
                if (ray->renderMethodFilter && !ray->renderMethodFilter(ray->actor, method, ray->filterData)) {
                    face++;
                    index++;
                    continue;
                }
                a = &points[face->vertices[0]];
                b = &points[face->vertices[1]];
                c = &points[face->vertices[2]];
                ab.x = b->x - a->x;
                ab.y = b->y - a->y;
                ab.z = b->z - a->z;
                bc.x = c->x - b->x;
                bc.y = c->y - b->y;
                bc.z = c->z - b->z;
                normal.x = bc.y * ab.z - bc.z * ab.y;
                normal.y = -(bc.x * ab.z - bc.z * ab.x);
                normal.z = bc.x * ab.y - bc.y * ab.x;
                distance = -(normal.x * a->x + normal.y * a->y + normal.z * a->z);
                toStart = normal.x * ray->start.x + normal.y * ray->start.y
                    + normal.z * ray->start.z + distance;
                toEnd = normal.x * ray->end.x + normal.y * ray->end.y
                    + normal.z * ray->end.z + distance;
                material = sprite->materialPalette->entries[face->material];
                if (toStart > 0.0f && toEnd < 0.0f || material->twoSided == 1 && toStart < 0.0f && toEnd > 0.0f) {
                    fraction = toStart / (toStart - toEnd);
                    if (fraction < ray->hitFraction) {
                        hit.x = fraction * ray->delta.x + ray->start.x;
                        hit.y = fraction * ray->delta.y + ray->start.y;
                        hit.z = fraction * ray->delta.z + ray->start.z;
                        cross.x = ab.y * normal.z - ab.z * normal.y;
                        cross.y = -(ab.x * normal.z - ab.z * normal.x);
                        cross.z = ab.x * normal.y - ab.y * normal.x;
                        if (cross.x * (hit.x - a->x) + cross.y * (hit.y - a->y)
                            + cross.z * (hit.z - a->z) > 0.0f) {
                            cross.x = bc.y * normal.z - bc.z * normal.y;
                            cross.y = -(bc.x * normal.z - bc.z * normal.x);
                            cross.z = bc.x * normal.y - bc.y * normal.x;
                            if (cross.x * (hit.x - b->x) + cross.y * (hit.y - b->y)
                                + cross.z * (hit.z - b->z) > 0.0f) {
                                ca.x = a->x - c->x;
                                ca.y = a->y - c->y;
                                ca.z = a->z - c->z;
                                cross.x = ca.y * normal.z - ca.z * normal.y;
                                cross.y = -(ca.x * normal.z - ca.z * normal.x);
                                cross.z = ca.x * normal.y - ca.y * normal.x;
                                if (cross.x * (hit.x - c->x) + cross.y * (hit.y - c->y)
                                    + cross.z * (hit.z - c->z) > 0.0f) {
                                    ray->hitFraction = fraction;
                                    ray->hitFace = index;
                                    result = 1;
                                }
                            }
                        }
                    }
                }
            }
            face++;
            index++;
        } while (face < end);
    }
    return result;
}
