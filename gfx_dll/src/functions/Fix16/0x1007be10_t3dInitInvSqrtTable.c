/* 0x1007be10 _t3dInitInvSqrtTable (named as in the Mac and PPC clients, initializeInverseSqrtTable here before): fills the table of the
   first guesses for 1 / square root (INV_SQRT in Mfloat.h), by the lowest bit of the exponent and the top six bits of the mantissa. Entry
   64, the one for 1, 4, 16 ..., comes out as 0, because its guess would need the next exponent, and is set to 0xff by hand. Gives 0; the
   only caller, _t3dInitMathGlobals 0x1007bc50, looks for negative numbers. */
#include <math.h>
#include "Fix16.h"

int _t3dInitInvSqrtTable(void)
{
    int i;
    unsigned int bits, result;
    unsigned char* to;

    for (i = 0, to = t3dg_pMathVars->invSqrtTable; i < 128; i++) {
        bits = (i | 0x1f80) << 17;
        *(float*)&result = 1.0f / (float)sqrt(*(float*)&bits);
        *to++ = (unsigned char)((result + 0x2000) >> 15);
    }
    t3dg_pMathVars->invSqrtTable[64] = 0xff;
    return 0;
}
