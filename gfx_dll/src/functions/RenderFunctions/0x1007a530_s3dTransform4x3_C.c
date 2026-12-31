/* 0x1007a530 s3dTransform4x3_C (named as in the Mac and PPC clients, transformVerticesWithMatrix here before): the same as
   s3dCulledTransform4x3_C 0x1007a4b0, for all `count` places. */
#include "RenderFunctions.h"

void s3dTransform4x3_C(T3D_XYZ* from, T3D_XYZ* to, float m[4][3], int count)
{
    float x, y, z;

    for (; count; count--) {
        x = from->x;
        y = from->y;
        z = from->z;
        to->x = (x * m[0][0]) + (y * m[1][0]) + (z * m[2][0]) + m[3][0];
        to->y = (x * m[0][1]) + (y * m[1][1]) + (z * m[2][1]) + m[3][1];
        to->z = (x * m[0][2]) + (y * m[1][2]) + (z * m[2][2]) + m[3][2];
        from++;
        to++;
    }
}
