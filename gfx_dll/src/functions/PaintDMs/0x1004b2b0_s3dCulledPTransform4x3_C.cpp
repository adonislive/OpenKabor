/* 0x1004b2b0 s3dCulledPTransform4x3_C (named as in the Mac and PPC clients, transformVertices_1004b2b0 here before): to = from * m for
   the points in use, the points of a definition made by s3dDefineDMSprite2 (32 bytes each); as s3dCulledTransform4x3_C 0x1007a4b0 for
   12-byte points. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "RenderFunctions.h"
}

extern "C" void s3dCulledPTransform4x3_C(S3D_PVERTEX2* from, T3D_XYZ* to, float m[4][3], int count, unsigned char* used)
{
    float x, y, z;

    for (; count; count--) {
        if (*used) {
            x = from->position.x;
            y = from->position.y;
            z = from->position.z;
            to->x = (x * m[0][0]) + (y * m[1][0]) + (z * m[2][0]) + m[3][0];
            to->y = (x * m[0][1]) + (y * m[1][1]) + (z * m[2][1]) + m[3][1];
            to->z = (x * m[0][2]) + (y * m[1][2]) + (z * m[2][2]) + m[3][2];
        }
        from++;
        to++;
        used++;
    }
}
