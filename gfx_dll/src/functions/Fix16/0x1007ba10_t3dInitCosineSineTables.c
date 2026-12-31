/* 0x1007ba10 _t3dInitCosineSineTables (named as in the PPC client, initializeCosineTable here before): fills the tables with the cosine
   and sine of the angles 0..511 (512 to the circle), as 16.16 numbers (rounded toward 0) and as floats. The sine of an angle is the
   cosine of the one a quarter of the circle (128) before it. Pi is written as 3.1415926535, a little too small, so the float sine of 0
   comes out as -1.35e-10. Gives 1. */
#include <math.h>
#include "Fix16.h"

int _t3dInitCosineSineTables(void)
{
    int* cosine = t3dg_pMathVars->cosineFix16;
    int* sine = t3dg_pMathVars->sineFix16;
    float* cosine_float = t3dg_pMathVars->cosine;
    float* sine_float = t3dg_pMathVars->sine;
    unsigned int i, j;
    double value;

    j = 128;
    i = 0;
    while (i < 512) {
        value = cos(i * (3.1415926535 / 256));
        cosine[i] = (int)(value * 65536.0);
        cosine_float[i] = (float)value;
        if (j == 512)
            j = 0;
        sine[j] = cosine[i];
        sine_float[j] = cosine_float[i++];
        j++;
    }
    return 1;
}
