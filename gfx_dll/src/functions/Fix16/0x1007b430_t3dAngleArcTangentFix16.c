/* 0x1007b430 t3dAngleArcTangentFix16: the direction of the point x, y as an angle (512 to the circle, rounded down to a whole number),
   for 16.16 numbers: 0 along x, 128 along y. *exact: 1 when the table has that very tangent, otherwise 0. For 0, 0 it gives 128. When y /
   x is so small that it comes out as 0, angles just below 256 and 512 give 256 and 512 instead of 255 and 511. t3dAngleArcTangentFloat
   0x1007be70 is the same for floats. Neither the DLL nor eqgame calls it. */
#include "Fix16.h"

__declspec(dllimport) void __stdcall DebugBreak(void);

int t3dAngleArcTangentFix16(int y, int x, int* exact)
{
    ArcTanTreeNode* node;
    int angle, quarter, t;

    if (y >= 0) {
        if (x > 0) {
            quarter = 1;
            t = fixedPointSafeDivide(y, x);
        } else {
            quarter = 2;
            if (x == 0) {
                *exact = 1;
                angle = 128;
                goto done;
            }
            t = fixedPointSafeDivide(y, -x);
        }
    } else {
        if (x < 0) {
            quarter = 3;
            t = fixedPointSafeDivide(y, x);
        } else {
            quarter = 4;
            if (x == 0) {
                *exact = 1;
                angle = 384;
                goto done;
            }
            t = fixedPointSafeDivide(y, -x);
        }
    }

    node = &t3dg_pMathVars->arcTanTree[64];
    for (;;) {
        if (t < node->tangentFix16) {
            if (node->smaller == node) {
                *exact = 0;
                break;
            }
            node = node->smaller;
        } else if (t > node->tangentFix16) {
            if (node->larger == node) {
                *exact = 0;
                break;
            }
            node = node->larger;
        } else {
            *exact = 1;
            break;
        }
    }

    angle = node - t3dg_pMathVars->arcTanTree;
    switch (quarter) {
    case 1:
        if (t < node->tangentFix16)
            angle--;
        break;
    case 2:
        angle = 256 - angle;
        if (t > node->tangentFix16)
            angle--;
        break;
    case 3:
        angle += 256;
        if (t < node->tangentFix16)
            angle--;
        break;
    case 4:
        angle = 512 - angle;
        if (t > node->tangentFix16)
            angle--;
        break;
    default:
        DebugBreak();
        break;
    }
done:
    return angle;
}
