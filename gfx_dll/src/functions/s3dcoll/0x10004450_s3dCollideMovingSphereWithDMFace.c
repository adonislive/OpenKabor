// COMPILE_FLAGS: /O2
/* 0x10004450 s3dCollideMovingSphereWithDMFace: tests the moving sphere against one face of a definition made by s3dDefineDMSprite, as
   s3dCollideMovingSphereWithEdgePolygon 0x10003a20 does for a polygon of a polyhedron: where the sphere meets the face's plane, moved back by its
   radius onto the face, is tested with s3dPointInDMFace 0x10004f60; a miss, or a sphere that moves along the plane, tests the face's
   three edges with s3dCollideMovingSphereWithDMEdge 0x10004b00. A passable face (flag 0x10) cannot be hit. 1 if anything was hit. The names are the
   Mac client's. The brackets inside the sums decide which product is loaded first; the bytes need those that
   are left. */
#include "Dmsprite.h"
#include "s3dcoll.h"

int __cdecl s3dPointInDMFace(T3D_XYZ* point, unsigned long flags, S3D_PLANE* plane, T3D_XYZ* a, T3D_XYZ* b,
    T3D_XYZ* c);                                                                                        /* 0x10004f60 */
int __cdecl s3dCollideMovingSphereWithDMEdge(S3D_COLLSPHERE_INFO* sphere, T3D_XYZ* from, T3D_XYZ* to);    /* 0x10004b00 */

int __cdecl s3dCollideMovingSphereWithDMFace(S3D_COLLSPHERE_INFO* sphere, S3D_DMSPRITEDEFINITION* definition, unsigned long number)
{
    int result = 0;
    DMSpriteData* data = definition->data;
    S3D_DMFACE* face = &data->faces[number];
    S3D_PLANE* plane = &data->planes[number];
    float toStart, toEnd, fraction, margin;
    T3D_XYZ point;
    T3D_XYZ *a, *b, *c;

    if (face->flags & 0x10)
        return 0;
    if ((((plane->normal.z * (sphere->direction.z))))
        + (((plane->normal.y) * (sphere->direction.y))
        + ((plane->normal.x * sphere->direction.x))) < 0.0f) {
        toStart = plane->normal.y * sphere->start.y
            + (plane->normal.z * sphere->start.z + plane->normal.x * sphere->start.x)
            + plane->distance;
        if (toStart > 0.0f) {
            toStart -= sphere->radius;
            toEnd = plane->normal.x * sphere->end.x + plane->normal.y * (sphere->end.y)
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
                                < (plane->normal.x * sphere->direction.x + plane->normal.y * sphere->direction.y)
                                + plane->normal.z * (sphere->direction.z)) {
                            result = 0;
                        } else {
                            a = &data->vertices[face->vertices[0]];
                            b = &data->vertices[face->vertices[1]];
                            c = &data->vertices[face->vertices[2]];
                            if (s3dPointInDMFace(&point, face->flags, plane, a, b, c)) {
                                sphere->hitNormal = plane->normal;
                                sphere->hitFraction = fraction;
                                result = 1;
                            } else {
                                if (s3dCollideMovingSphereWithDMEdge(sphere, a, b))
                                    result = 1;
                                if (s3dCollideMovingSphereWithDMEdge(sphere, b, c))
                                    result = 1;
                                if (s3dCollideMovingSphereWithDMEdge(sphere, c, a))
                                    result = 1;
                            }
                        }
                    }
                } else {
                    a = &data->vertices[face->vertices[0]];
                    b = &data->vertices[face->vertices[1]];
                    c = &data->vertices[face->vertices[2]];
                    if (s3dCollideMovingSphereWithDMEdge(sphere, a, b))
                        result = 1;
                    if (s3dCollideMovingSphereWithDMEdge(sphere, b, c))
                        result = 1;
                    if (s3dCollideMovingSphereWithDMEdge(sphere, c, a))
                        result = 1;
                }
            }
        }
    }
    return result;
}
