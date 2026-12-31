// COMPILE_FLAGS: /O2
/* 0x10006350 s3dCollideRayWithDMSprite: a ray against the faces of a DM sprite whose definition s3dDefineDMSprite made
   (s3dCollideRayWithRegion 0x10005a40, s3dCollideRayWithHSprite 0x10006130): a face it crosses from the front (or, if its
   material is two-sided, from the back) nearer than the nearest hit so far becomes the nearest hit, with its number plus 1; 1 if one
   did. Faces whose render method the ray's filter refuses, and faces left out at this detail (flag 0x01) or passable (0x10) unless the ray
   asks for them, are left out. */
#include "Materapi.h"
#include "Dmsprite.h"
#include "s3dcoll.h"

int __cdecl s3dPointInDMFace(T3D_XYZ* point, unsigned long flags, S3D_PLANE* plane, T3D_XYZ* a, T3D_XYZ* b,
    T3D_XYZ* c);   /* 0x10004f60 */

int __cdecl s3dCollideRayWithDMSprite(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEINSTANCE* sprite)   /* 0x10006350 */
{
    int result = 0;
    S3D_DMSPRITEDEFINITION* definition = sprite->definition;
    S3D_PLANE* plane;
    T3D_XYZ* points;
    S3D_DMFACE* face;
    S3D_DMFACE* end;
    unsigned int index, method;
    MaterialDefinition* material;
    T3D_XYZ hit;
    float toStart, toEnd;       /* toStart: then how far along the hit is, 0..1 */

    if (!definition->data->planes)
        return 0;
    points = definition->data->vertices;
    face = definition->data->faces;
    end = definition->data->faces + definition->data->numFaces;
    plane = definition->data->planes;   /* set here: its place among the pointers decides the order of the factors in the two sums */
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
                    plane++;
                    index++;
                    continue;
                }
                toStart = ray->start.x * plane->normal.x + ray->start.y * plane->normal.y
                    + ray->start.z * plane->normal.z + plane->distance;
                toEnd = ray->end.x * plane->normal.x + ray->end.y * plane->normal.y
                    + ray->end.z * plane->normal.z + plane->distance;
                if (toStart > 0.0f && toEnd < 0.0f || material->twoSided == 1 && toStart < 0.0f && toEnd > 0.0f) {
                    toStart = toStart / (toStart - toEnd);
                    if (toStart < ray->hitFraction) {
                        hit.x = toStart * ray->delta.x + ray->start.x;
                        hit.y = toStart * ray->delta.y + ray->start.y;
                        hit.z = toStart * ray->delta.z + ray->start.z;
                        if (s3dPointInDMFace(&hit, face->flags, plane, &points[face->vertices[0]], &points[face->vertices[1]],
                                &points[face->vertices[2]])) {
                            ray->hitFraction = toStart;
                            ray->hitFace = index;
                            result = 1;
                        }
                    }
                }
            }
            face++;
            plane++;
            index++;
        } while (face < end);
    }
    return result;
}
