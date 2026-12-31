/* 0x1004b330 transformPackedVertices (our name): to = from * scale * m for the points in use, the
   points given as three shorts each (a DM track's frame, s3dTransformObjectDMSpriteToEyeSpace2 0x1004e200). */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "RenderFunctions.h"
}

extern "C" void transformPackedVertices(short* from, T3D_XYZ* to, float m[4][3], int count, unsigned char* used, float scale)
{
    float x, y, z;

    for (; count; count--) {
        if (*used) {
            x = from[0] * scale;
            y = from[1] * scale;
            z = from[2] * scale;
            to->x = (x * m[0][0]) + (y * m[1][0]) + (z * m[2][0]) + m[3][0];
            to->y = (x * m[0][1]) + (y * m[1][1]) + (z * m[2][1]) + m[3][1];
            to->z = (x * m[0][2]) + (y * m[1][2]) + (z * m[2][2]) + m[3][2];
        }
        from += 3;
        to++;
        used++;
    }
}
