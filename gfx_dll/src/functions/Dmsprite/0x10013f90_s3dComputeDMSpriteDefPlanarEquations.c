/* 0x10013f90 s3dComputeDMSpriteDefPlanarEquations: the plane of each face of a definition; with `axes` 1, it also marks on each face
   the axis it faces most (2: z, 4: x, 8: y). A definition made by s3dDefineDMSprite gets the list of planes here; if it has one
   already, nothing is done. One made by s3dDefineDMSprite2 has room for the planes only without skin runs; with them nothing is done.
   Always gives 0. Which form the source needs, in the second kind (data2, the packed one): firstEdgeY and firstEdgeZ as a load and a
   subtract, the plane's distance built in steps with copies of the corner's z and y (as in
   s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes2 0x100495c0), and the brackets round firstEdgeX, the second edge and the normal.
   Each bracket is one step more for the compiler's scheduler, which cuts the code every
   81 steps; without the seven the cut comes too late and the copies of the normal stand in another order. */
#include "Dmsprite.h"
#include "RenderFunctions.h"

int __cdecl s3dComputeDMSpriteDefPlanarEquations(S3D_DMSPRITEDEFINITION* definition, int axes)   /* 0x10013f90 */
{
    DMSpriteData* data = definition->data;
    DMSpriteData2* data2;
    S3D_DMFACE* face;
    S3D_DMFACE2* face2;
    S3D_PLANE* plane;
    T3D_XYZ* p0;
    T3D_XYZ* p1;
    T3D_XYZ* p2;
    S3D_PVERTEX2* q0;
    S3D_PVERTEX2* q1;
    S3D_PVERTEX2* q2;
    T3D_XYZ edge;
    float firstEdgeX, firstEdgeY, firstEdgeZ;
    T3D_XYZ normal;
    float inverse;
    T3D_XYZ* points;
    S3D_PVERTEX2* points2;
    int count;
    float d, py, pz;
    float ax, ay, az;
    int i;

    if (data) {
        if (data->numFaces > 0 && !data->planes) {
            data->planes = (S3D_PLANE*)t3dAllocateMemory(data->numFaces * sizeof(S3D_PLANE));
            if (data->planes) {
                points = data->vertices;
                face = data->faces;
                count = data->numFaces;
                plane = data->planes;
                for (i = 0; i < count; i++, face++, plane++) {
                    p0 = &points[face->vertices[0]];
                    p1 = &points[face->vertices[1]];
                    p2 = &points[face->vertices[2]];
                    firstEdgeX = p1->x - p0->x;
                    firstEdgeY = p1->y - p0->y;
                    firstEdgeZ = p1->z - p0->z;
                    edge.x = p2->x - p1->x;
                    edge.y = p2->y - p1->y;
                    edge.z = p2->z - p1->z;
                    normal.x = edge.y * firstEdgeZ - edge.z * firstEdgeY;
                    normal.y = -(edge.x * firstEdgeZ - edge.z * firstEdgeX);
                    normal.z = edge.x * firstEdgeY - edge.y * firstEdgeX;
                    inverse = t3dFloatInvSqrt(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
                    normal.x *= inverse;
                    normal.y *= inverse;
                    normal.z *= inverse;
                    plane->normal = normal;
                    plane->distance = -(normal.x * p0->x + normal.y * p0->y + normal.z * p0->z);
                    if (axes == 1) {
                        ax = plane->normal.x > 0.0f ? plane->normal.x : -plane->normal.x;
                        ay = plane->normal.y > 0.0f ? plane->normal.y : -plane->normal.y;
                        az = plane->normal.z > 0.0f ? plane->normal.z : -plane->normal.z;
                        if (ax > ay) {
                            if (ax > az)
                                face->flags |= 4;
                            else
                                face->flags |= 2;
                        } else if (ay > az)
                            face->flags |= 8;
                        else
                            face->flags |= 2;
                    }
                }
            }
        }
    } else {
        data2 = definition->data2;
        if (data2->numFaces > 0 && data2->planes) {
            plane = data2->planes;
            points2 = data2->vertices;
            face2 = data2->faces;
            count = data2->numFaces;
            for (i = 0; i < count; i++, face2++, plane++) {
                q0 = &points2[face2->vertices[0]];
                q1 = &points2[face2->vertices[1]];
                q2 = &points2[face2->vertices[2]];
                firstEdgeX = (q1->position.x - q0->position.x);
                firstEdgeY = q1->position.y;
                firstEdgeY -= q0->position.y;
                firstEdgeZ = q1->position.z;
                firstEdgeZ -= q0->position.z;
                edge.x = (q2->position.x - q1->position.x);
                edge.y = (q2->position.y - q1->position.y);
                edge.z = (q2->position.z - q1->position.z);
                normal.x = (edge.y * firstEdgeZ - edge.z * firstEdgeY);
                normal.y = (-(edge.x * firstEdgeZ - edge.z * firstEdgeX));
                normal.z = (edge.x * firstEdgeY - edge.y * firstEdgeX);
                inverse = t3dFloatInvSqrt(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
                normal.x *= inverse;
                normal.y *= inverse;
                normal.z *= inverse;
                plane->normal = normal;
                pz = q0->position.z;
                d = normal.z * pz;
                py = q0->position.y;
                d += normal.y * py;
                d += normal.x * q0->position.x;
                plane->distance = -d;
                if (axes == 1) {
                    ax = plane->normal.x > 0.0f ? plane->normal.x : -plane->normal.x;
                    ay = plane->normal.y > 0.0f ? plane->normal.y : -plane->normal.y;
                    az = plane->normal.z > 0.0f ? plane->normal.z : -plane->normal.z;
                    if (ax > ay) {
                        if (ax > az)
                            face2->flags |= 4;
                        else
                            face2->flags |= 2;
                    } else if (ay > az)
                        face2->flags |= 8;
                    else
                        face2->flags |= 2;
                }
            }
        }
    }
    return 0;
}
