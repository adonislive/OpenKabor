/* Geom.h -- planes, edges and polygons: making a plane and reading or setting its equation, the vertices and length of an edge, the
   edges of an edge polygon, the vertices and plane of a polygon, and the normal of a polygon. "Geom" is a hint from the Mac client's
   file list (SRC/database/Geom.c); nothing in this DLL names the file.
   The DLL itself calls only t3dCalculateNormalToEdgePolygon 0x10016430 and t3dCalculateNormalToPolygon 0x10016550, and eqgame calls none
   of them. */
#ifndef GEOM_H
#define GEOM_H

#include "World.h"

typedef struct _T3D_PLANAREQUATION {        /* the name is the PPC client's (CreateEdgePolygon 0x1003e2f0); a DM sprite's faces have the same
                                               record under the name S3D_PLANE (Dmsprite.h) */
    T3D_XYZ normal;                         /* 0x00 */
    float distance;                         /* 0x0C minus the product of the normal and a point of the plane (t3dCalculateNormalToPolygon) */
} T3D_PLANAREQUATION;

typedef struct Plane {                      /* 0x14 bytes; our name (t3dCreatePlane 0x10016170) */
    int type;                               /* 0x00 always 0x2f */
    T3D_XYZ normal;                         /* 0x04 */
    float distance;                         /* 0x10 the product of the normal and a point of the plane in a view's planes (calculatePlaneEquation
                                               0x10041d10, s3dTransformFrustumPlanesToObjectSpace 0x10049d80); minus that product in a
                                               plane taken from a T3D_PLANAREQUATION (t3dGetPolygonPlane 0x100163f0, 0x1000a260) */
} Plane;

typedef struct Frustum {                    /* 0xD8 bytes: the space a camera sees, in the world; our name. t3dSetCameraFrustum 0x10041df0
                                               makes one, and the render context has one at 0x518 */
    T3D_XYZ corners[8];                     /* 0x00 4 on the near plane, then the same 4 on the far one: seen by the camera (x across,
                                               y up, z forward) at -x +y, +x +y, +x -y, -x -y */
    Plane planes[6];                        /* 0x60 below, above, left, right, near, far, in the order of the bits of the render context's
                                               clipFlags (T3ddev.h); the normals point inward */
} Frustum;

typedef struct T3D_EDGE {                   /* 0x14 bytes; the name is the Mac and PPC clients' (s3dCollideMovingSphereWithEdge 0x10003e00) */
    int type;                               /* 0x00 always 0x32 */
    T3D_XYZ* vertex1;                       /* 0x04 from this one */
    T3D_XYZ* vertex2;                       /* 0x08 to this one */
    float length;                           /* 0x0C */
    float inverseLength;                    /* 0x10 1 / its length. Only the binary world file's reader sets it (0x1002deb0);
                                               CreateEdgePolygon 0x1003e2f0, for text files, leaves it 0, although
                                               s3dCollideMovingSphereWithEdge 0x10003e00 multiplies by it and with 0
                                               never finds a hit: the DLL's own mistake. The game's own files are all binary */
} T3D_EDGE;

typedef struct XYEdge {                     /* our name (t3dGetXYEdgeVertex1 0x10016280); nothing in the DLL makes one */
    int type;                               /* 0x00 */
    int field_04, field_08, field_0C;       /* 0x04 nothing in the DLL uses these three; no function of the clients is named
                                               after such an edge */
    T3D_XYZ* vertex1;                       /* 0x10 */
    T3D_XYZ* vertex2;                       /* 0x14 */
    float length;                           /* 0x18 */
} XYEdge;

typedef struct T3D_tagEDGEPOLYGON {         /* 0x20 bytes; the name is the Mac and PPC clients' (CreateEdgePolygon 0x1003e2f0 makes one) */
    int type;                               /* 0x00 always 0x33 */
    unsigned int numEdges;                  /* 0x04 */
    T3D_EDGE* edges;                        /* 0x08 */
    T3D_PLANAREQUATION plane;               /* 0x0C */
    int dominantAxis;                       /* 0x1C the part of the normal that is largest: 2: x, 3: y, else z; its points are tested in
                                               the plane of the other two (s3dPointInEdgePolygon 0x10004230) */
} T3D_EDGEPOLYGON;

typedef struct T3D_POLYGON {                /* 0x2C bytes; the name is the PPC client's (_t3dCompute3DSpritePlane) */
    int type;                               /* 0x00 always 0x34 */
    unsigned int numVertices;               /* 0x04 */
    unsigned int* vertexIndexList;          /* 0x08 the numbers of its vertices */
    T3D_XYZ* vertexList;                    /* 0x0C the vertices they are numbers of */
    T3D_PLANAREQUATION plane;               /* 0x10 */
    unsigned int number;                    /* 0x20 its number in the 3D sprite */
    struct T3D_POLYGON* frontTree;          /* 0x24 the BSP tree; which is which comes from the parser's grammar (rule 455:
                                               FRONTTREE, then BACKTREE) */
    struct T3D_POLYGON* backTree;           /* 0x28 nothing in the DLL reads the two */
} T3D_POLYGON;

void* __cdecl t3dAllocateMemory(unsigned int size);                                     /* 0x10081140 */
float __cdecl t3dFloatInvSqrt_C(float x);                                               /* 0x1007c2a0 */

#endif
