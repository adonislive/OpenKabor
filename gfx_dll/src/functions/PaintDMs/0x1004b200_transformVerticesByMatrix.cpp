/* 0x1004b200 transformVerticesByMatrix (our name): turns and moves the points that inView marks by a 4 x 3 matrix. The points
   are 0x20 bytes each, as in a DM sprite's definition made by s3dDefineDMSprite2; the results are three floats each. The sky uses it. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
#include "Matrixasm.h"
extern "C" {
#include "Dmsprite.h"
}

extern "C" void transformVerticesByMatrix(S3D_PVERTEX2* from, T3D_XYZ* to, float* matrix, int count, unsigned char* inView)
{
    for (; count; from++, to++, inView++, count--) {
        if (*inView) {
            TRANSFORM_POINT_ASM(from, matrix, to)
        }
    }
}
