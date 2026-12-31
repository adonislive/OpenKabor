// COMPILE_FLAGS: /O2
/* 0x10006fa0 s3dCollideRayWithDynamicDMSprite2: a ray against the faces of a DM sprite made by s3dDefineDMSprite2 (s3dCollideRayWithHSprite
   0x10006130 and s3dCollideRayWithRegion 0x10005a40 ask it): as s3dCollideRayWithDynamicDMSpriteInRC2 0x10007940, with the definition's own
   points, each copied out of its record first; a track that moves them is not looked at. The nearest face it crosses from the front (or
   from behind, for a two-sided material) nearer than the nearest hit so far becomes the nearest hit, with its number plus 1; 1 if one did.
   Material groups whose render method the ray's filter refuses are left out, and so are faces left out at this detail (flag 0x01) or
   passable (0x10) unless the ray asks for them. */
#include "Dmsprite.h"
#include "Materapi.h"
#include "s3dcoll.h"

int __cdecl s3dCollideRayWithDynamicDMSprite2(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEINSTANCE* sprite)   /* 0x10006fa0 */
{
    int result = 0;
    S3D_DMSPRITEDEFINITION* definition = sprite->definition;
    S3D_DMFACE2* face;
    S3D_DMFACE2* end;
    S3D_PVERTEX2* points;
    S3D_PVERTEX2* from;
    DMMaterialRun* group;
    int index = 0;
    unsigned int count, method;
    MaterialDefinition* material;
    T3D_XYZ a, b, c, ab, bc, ca, normal, hit, cross;
    float distance, toStart, toEnd, fraction;

    face = definition->data2->faces;
    end = definition->data2->faces + definition->data2->numFaces;
    points = definition->data2->vertices;
    group = definition->data2->faceMaterialGroups;
    while (face < end) {
        material = sprite->materialPalette->entries[group->material];
        count = group->count;
        method = material->renderMethod;
        if (method & 0x80000000)
            method = ray->context->userDefinedRenderMethods[method & 0x7fffffff];
        if (ray->renderMethodFilter && !ray->renderMethodFilter(ray->actor, method, ray->filterData)) {
            face += count;
            index += count;
            group++;
            continue;
        }
        while (count) {
            if (ray->testAllFaces == 1 || !(face->flags & 0x11)) {
                /* the brackets round a coordinate make the compiler copy it through the FPU, as in s3dCollideMovingSphereWithDMFace2 0x10004760 */
                from = &points[face->vertices[0]];
                a.x = from->position.x;
                a.y = (from->position.y);
                a.z = (from->position.z);
                from = &points[face->vertices[1]];
                b.x = from->position.x;
                b.y = (from->position.y);
                b.z = (from->position.z);
                from = &points[face->vertices[2]];
                c.x = from->position.x;
                c.y = (from->position.y);
                c.z = (from->position.z);
                ab.x = b.x - a.x;
                ab.y = b.y - a.y;
                ab.z = b.z - a.z;
                bc.x = c.x - b.x;
                bc.y = c.y - b.y;
                bc.z = c.z - b.z;
                normal.x = bc.y * ab.z - bc.z * ab.y;
                normal.y = -(bc.x * ab.z - bc.z * ab.x);
                normal.z = bc.x * ab.y - bc.y * ab.x;
                distance = -(normal.x * a.x + normal.y * a.y + normal.z * a.z);
                toStart = normal.x * ray->start.x + normal.y * ray->start.y
                    + normal.z * ray->start.z + distance;
                toEnd = normal.x * ray->end.x + normal.y * ray->end.y
                    + normal.z * ray->end.z + distance;
                if (toStart > 0.0f && toEnd < 0.0f || material->twoSided == 1 && toStart < 0.0f && toEnd > 0.0f) {
                    fraction = toStart / (toStart - toEnd);
                    if (fraction < ray->hitFraction) {
                        hit.x = fraction * ray->delta.x + ray->start.x;
                        hit.y = fraction * ray->delta.y + ray->start.y;
                        hit.z = fraction * ray->delta.z + ray->start.z;
                        cross.x = ab.y * normal.z - ab.z * normal.y;
                        cross.y = -(ab.x * normal.z - ab.z * normal.x);
                        cross.z = ab.x * normal.y - ab.y * normal.x;
                        if (cross.x * (hit.x - a.x) + cross.y * (hit.y - a.y)
                            + cross.z * (hit.z - a.z) > 0.0f) {
                            cross.x = bc.y * normal.z - bc.z * normal.y;
                            cross.y = -(bc.x * normal.z - bc.z * normal.x);
                            cross.z = bc.x * normal.y - bc.y * normal.x;
                            if (cross.x * (hit.x - b.x) + cross.y * (hit.y - b.y)
                                + cross.z * (hit.z - b.z) > 0.0f) {
                                ca.x = a.x - c.x;
                                ca.y = a.y - c.y;
                                ca.z = a.z - c.z;
                                cross.x = ca.y * normal.z - ca.z * normal.y;
                                cross.y = -(ca.x * normal.z - ca.z * normal.x);
                                cross.z = ca.x * normal.y - ca.y * normal.x;
                                if (cross.x * (hit.x - c.x) + cross.y * (hit.y - c.y)
                                    + cross.z * (hit.z - c.z) > 0.0f) {
                                    ray->hitFraction = fraction;
                                    ray->hitFace = index + 1;
                                    result = 1;
                                }
                            }
                        }
                    }
                }
            }
            face++;
            index++;
            count--;
        }
        group++;
    }
    return result;
}
