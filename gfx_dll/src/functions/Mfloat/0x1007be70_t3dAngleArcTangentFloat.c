/* 0x1007be70 t3dAngleArcTangentFloat: the direction of the point x, y as an angle, 0 to 511 (512 to the circle, rounded down to a whole
   number): 0 along x, 128 along y. *exact: 1 when the table has that very tangent, otherwise 0. For 0, 0 it gives 128. The table's
   tangent of 0 is a hair under 0 (_t3dInitCosineSineTables 0x1007ba10), so for y 0 *exact is 0, and with a negative x the angle is 255
   instead of 256. */
#include "Mfloat.h"

__declspec(dllimport) void __stdcall DebugBreak(void);

#define LIMIT_TANGENT(t) if (t > 1e30f) t = 1e30f; else if (t < -1e30f) t = -1e30f

/* The compiler copies a shared end into the branches of the first function of a file. This one was not the first in its file, so an empty
   function stands in front of it; the linker leaves it out. */
__inline void notFirst(void) { }
extern void notFirst(void);

float t3dAngleArcTangentFloat(float y, float x, int* exact)
{
    ArcTanTreeNode* node;
    unsigned int angle;
    int quarter;
    float t;

    if (y >= 0.0f) {
        if (x > 0.0f) {
            quarter = 1;
            t = y / x;
            LIMIT_TANGENT(t);
        } else {
            quarter = 2;
            if (x == 0.0f) {
                *exact = 1;
                angle = 128;
                goto done;
            }
            t = y / (-x);
            LIMIT_TANGENT(t);
        }
    } else {
        if (x < 0.0f) {
            quarter = 3;
            t = y / x;
            LIMIT_TANGENT(t);
        } else {
            quarter = 4;
            if (x == 0.0f) {
                *exact = 1;
                angle = 384;
                goto done;
            }
            t = y / (-x);
            LIMIT_TANGENT(t);
        }
    }

    node = &t3dg_pMathVars->arcTanTree[64];
    for (;;) {
        if (t < node->tangent) {
            if (node->smaller == node) {
                *exact = 0;
                break;
            }
            node = node->smaller;
        } else if (t > node->tangent) {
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
        if (t < node->tangent)
            angle--;
        break;
    case 2:
        angle = 256 - angle;
        if (t > node->tangent)
            angle--;
        break;
    case 3:
        angle += 256;
        if (t < node->tangent)
            angle--;
        break;
    case 4:
        angle = 512 - angle;
        if (t > node->tangent)
            angle--;
        break;
    default:
        DebugBreak();
        break;
    }
done:
    return (float)angle;
}
