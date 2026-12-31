/* 0x1007a4b0 s3dCulledTransform4x3_C (named as in the Mac and PPC clients, transformVerticesWithLighting here before; there is no light in
   it): turns and moves `count` places by the matrix m, whose last row is the way it moves them: to[i] = from[i] * m, only where used[i] is
   not 0. from and to can be the same. */
#include "RenderFunctions.h"

void s3dCulledTransform4x3_C(T3D_XYZ* from, T3D_XYZ* to, float m[4][3], int count, unsigned char* used)
{
    float x, y, z;

    for (; count; count--) {
        if (*used) {
            x = from->x;
            y = from->y;
            z = from->z;
            to->x = (x * m[0][0]) + (y * m[1][0]) + (z * m[2][0]) + m[3][0];
            to->y = (x * m[0][1]) + (y * m[1][1]) + (z * m[2][1]) + m[3][1];
            to->z = (x * m[0][2]) + (y * m[1][2]) + (z * m[2][2]) + m[3][2];
        }
        from++;
        to++;
        used++;
    }
}
