/* 0x1007ce50 t3dNormalize: to = v at length 1. to can be v. A v of length 0 stays 0. Gives 0. Neither the DLL nor eqgame calls it. */
#include "Mfloat.h"

int t3dNormalize(float* v, float* to)
{
    float z = v[2], y = v[1], x = v[0];
    float square = x * x + y * y + z * z, scale;

    INV_SQRT(square, scale);
    to[0] = v[0] * scale;
    to[1] = v[1] * scale;
    to[2] = v[2] * scale;
    return 0;
}
