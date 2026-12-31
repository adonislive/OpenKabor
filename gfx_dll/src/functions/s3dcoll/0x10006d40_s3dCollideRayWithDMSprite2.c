// COMPILE_FLAGS: /O2
/* 0x10006d40 s3dCollideRayWithDMSprite2: a ray against the faces of a DM sprite whose definition s3dDefineDMSprite2 made
   (s3dCollideRayWithRegion 0x10005a40, s3dCollideRayWithHSprite 0x10006130), as s3dCollideRayWithDMSprite 0x10006350
   does for one s3dDefineDMSprite made: a face it crosses nearer than the nearest hit so far becomes the nearest hit, with its number
   plus 1; 1 if one did. The faces come in runs of one material (faceMaterialGroups: how many, the material); a run whose render method the
   ray's filter refuses is left out, and so are faces left out at this detail (flag 0x01) or passable (0x10) unless the ray asks for them.
   It takes a face from either side, where s3dCollideRayWithDMSprite 0x10006350 asks the material whether it is two-sided. */
#include "Materapi.h"
#include "Dmsprite.h"
#include "s3dcoll.h"

int __cdecl s3dPointInDMFace(T3D_XYZ* point, unsigned long flags, S3D_PLANE* plane, T3D_XYZ* a, T3D_XYZ* b,
    T3D_XYZ* c);   /* 0x10004f60 */

int __cdecl s3dCollideRayWithDMSprite2(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEDEFINITION* definition, S3D_MATERIALPALETTE* palette)   /* 0x10006d40 */
{
    int result = 0;
    S3D_PLANE* plane;
    S3D_PVERTEX2* points;
    S3D_PVERTEX2* from;
    S3D_DMFACE2* face;
    S3D_DMFACE2* end;
    DMMaterialRun* group;
    unsigned int count, method;
    int index;
    float toStart, toEnd, fraction;
    T3D_XYZ hit, a, b, c;

    if (!definition->data2->planes)
        return 0;
    points = definition->data2->vertices;
    face = definition->data2->faces;
    end = definition->data2->faces + definition->data2->numFaces;
    plane = definition->data2->planes;   /* set here: its place among the pointers decides the order inside the two sums */
    group = definition->data2->faceMaterialGroups;
    index = 0;
    while (face < end) {
        count = group->count;
        method = palette->entries[group->material]->renderMethod;
        if (method & 0x80000000)
            method = ray->context->userDefinedRenderMethods[method & 0x7fffffff];
        if (ray->renderMethodFilter && !ray->renderMethodFilter(ray->actor, method, ray->filterData)) {
            face += count;
            plane += count;
            index += count;
            group++;
            continue;
        }
        while (count) {
            /* the step written out at each of these two, as at the end: count keeps its register only with that many uses */
            if (ray->testAllFaces != 1 && (face->flags & 0x11)) {
                face++;
                plane++;
                index++;
                count--;
                continue;
            }
            toStart = ray->start.x * plane->normal.x + ray->start.y * plane->normal.y
                + ray->start.z * plane->normal.z + plane->distance;
            toEnd = ray->end.x * plane->normal.x + ray->end.y * plane->normal.y
                + ray->end.z * plane->normal.z + plane->distance;
            if (toStart >= 0.0f && toEnd >= 0.0f || toStart < 0.0f && toEnd < 0.0f) {
                face++;
                plane++;
                index++;
                count--;
                continue;
            }
            fraction = toStart / (toStart - toEnd);
            if (fraction < ray->hitFraction) {
                hit.x = fraction * ray->delta.x + ray->start.x;
                hit.y = fraction * ray->delta.y + ray->start.y;
                hit.z = fraction * ray->delta.z + ray->start.z;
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
                if (s3dPointInDMFace(&hit, face->flags, plane, &a, &b, &c)) {
                    ray->hitFraction = fraction;
                    ray->hitFace = index + 1;
                    result = 1;
                }
            }
            face++;
            plane++;
            index++;
            count--;
        }
        group++;
    }
    return result;
}
