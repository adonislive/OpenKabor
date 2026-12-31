// COMPILE_FLAGS: /O2
/* 0x10004760 s3dCollideMovingSphereWithDMFace2: s3dCollideMovingSphereWithDMFace 0x10004450 for a definition made by
   s3dDefineDMSprite2: the same test; the face's three points are copied out of the definition's first. 1 if anything was hit. The
   names are the Mac client's. The brackets inside the sums decide which product is loaded first, as there; those round a copied
   coordinate make the compiler copy it through the FPU. */
#include "Dmsprite.h"
#include "s3dcoll.h"

int __cdecl s3dPointInDMFace(T3D_XYZ* point, unsigned long flags, S3D_PLANE* plane, T3D_XYZ* a, T3D_XYZ* b,
    T3D_XYZ* c);                                                                                        /* 0x10004f60 */
int __cdecl s3dCollideMovingSphereWithDMEdge(S3D_COLLSPHERE_INFO* sphere, T3D_XYZ* from, T3D_XYZ* to);    /* 0x10004b00 */

int __cdecl s3dCollideMovingSphereWithDMFace2(S3D_COLLSPHERE_INFO* sphere, S3D_DMSPRITEDEFINITION* definition, unsigned long number)
{
    int result = 0;
    DMSpriteData2* data = definition->data2;
    S3D_PLANE* plane = &data->planes[number];
    S3D_DMFACE2* face = &data->faces[number];
    float toStart, toEnd, fraction, margin;
    T3D_XYZ point;
    T3D_XYZ a, b, c;
    S3D_PVERTEX2* from;

    if (face->flags & 0x10)
        return 0;
    if (((plane->normal.z * sphere->direction.z + plane->normal.x * sphere->direction.x
        + (((plane->normal.y) * (sphere->direction.y))))) < 0.0f) {
        toStart = plane->normal.y * sphere->start.y
            + (plane->normal.z * sphere->start.z + plane->normal.x * sphere->start.x)
            + plane->distance;
        if (toStart > 0.0f) {
            toStart -= sphere->radius;
            toEnd = plane->normal.x * sphere->end.x + plane->normal.y * sphere->end.y
                + plane->normal.z * sphere->end.z + plane->distance - sphere->radius;
            if (toEnd < 0.0f) {
                if (toStart != toEnd) {
                    fraction = toStart / (toStart - toEnd);
                    margin = sphere->invLength * 0.0001f;
                    if (fraction <= margin + sphere->hitFraction) {
                        if (fraction >= 0.0f) {
                            point.x = fraction * sphere->delta.x + sphere->start.x
                                - plane->normal.x * sphere->radius;
                            point.y = fraction * sphere->delta.y + sphere->start.y
                                - (plane->normal.y) * sphere->radius;
                            point.z = fraction * sphere->delta.z + sphere->start.z
                                - plane->normal.z * sphere->radius;
                        } else {
                            toStart += sphere->radius;
                            fraction = 0.0f;
                            point.x = sphere->start.x - toStart * plane->normal.x;
                            point.y = sphere->start.y - toStart * plane->normal.y;
                            point.z = sphere->start.z - toStart * plane->normal.z;
                        }
                        if (fraction >= sphere->hitFraction - margin
                            && sphere->hitNormal.x * sphere->direction.x + sphere->hitNormal.y * sphere->direction.y
                                + sphere->hitNormal.z * sphere->direction.z
                                < plane->normal.x * sphere->direction.x + plane->normal.y * sphere->direction.y
                                + plane->normal.z * sphere->direction.z) {
                            result = 0;
                        } else {
                            from = &data->vertices[face->vertices[0]];
                            a.x = from->position.x;
                            a.y = (from->position.y);
                            a.z = (from->position.z);
                            from = &data->vertices[face->vertices[1]];
                            b.x = from->position.x;
                            b.y = (from->position.y);
                            b.z = (from->position.z);
                            from = &data->vertices[face->vertices[2]];
                            c.x = from->position.x;
                            c.y = (from->position.y);
                            c.z = (from->position.z);
                            if (s3dPointInDMFace(&point, face->flags, plane, &a, &b, &c)) {
                                sphere->hitNormal = plane->normal;
                                sphere->hitFraction = fraction;
                                result = 1;
                            } else {
                                if (s3dCollideMovingSphereWithDMEdge(sphere, &a, &b))
                                    result = 1;
                                if (s3dCollideMovingSphereWithDMEdge(sphere, &b, &c))
                                    result = 1;
                                if (s3dCollideMovingSphereWithDMEdge(sphere, &c, &a))
                                    result = 1;
                            }
                        }
                    }
                } else {
                    from = &data->vertices[face->vertices[0]];
                    a.x = from->position.x;
                    a.y = (from->position.y);
                    a.z = (from->position.z);
                    from = &data->vertices[face->vertices[1]];
                    b.x = from->position.x;
                    b.y = (from->position.y);
                    b.z = (from->position.z);
                    from = &data->vertices[face->vertices[2]];
                    c.x = from->position.x;
                    c.y = (from->position.y);
                    c.z = (from->position.z);
                    if (s3dCollideMovingSphereWithDMEdge(sphere, &a, &b))
                        result = 1;
                    if (s3dCollideMovingSphereWithDMEdge(sphere, &b, &c))
                        result = 1;
                    if (s3dCollideMovingSphereWithDMEdge(sphere, &c, &a))
                        result = 1;
                }
            }
        }
    }
    return result;
}
