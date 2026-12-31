/* 0x1007bc50 _t3dInitMathGlobals (named as in the Mac and PPC clients, initializeTrigonometryTables here before): makes t3dg_pMathVars,
   the tables of all the math functions. t3dInitializeLibrary 0x10080650 calls it. Gives 1; the negative answers don't happen, for
   t3dAllocateMemory 0x10081140 never gives 0 for this size, and the functions that fill the tables don't fail. */
#include <math.h>
#include "Fix16.h"

void* t3dAllocateMemory(unsigned int size);     /* 0x10081140 */

int _t3dInitMathGlobals(void)
{
    unsigned int i;
    int result, power, number;
    float value;
    InverseEntry* inverse;
    PowerOfTwo *to, *end;

    t3dg_pMathVars = (MathVars*)t3dAllocateMemory(sizeof(MathVars));
    if (t3dg_pMathVars == 0)
        return -10240;
    for (i = 0; i < 0x1000; i++) {
        t3dg_pMathVars->sqrtTable[i] = (unsigned short)(sqrt(i) * 1024.0);
        t3dg_pMathVars->sqrtTwiceTable[i] = (unsigned short)(sqrt(i << 1) * 512.0);
    }
    result = _t3dInitCosineSineTables();
    if (result < 0)
        return result;
    result = _t3dInitArcTanTree();
    if (result < 0)
        return result;
    inverse = t3dg_pMathVars->inverseTable;
    inverse->inverse = 0xffffffff;
    inverse->inverseSquare = 0xffffffff;
    inverse++;
    inverse->inverse = 0xffffffff;
    inverse->inverseSquare = 0xffffffff;
    inverse++;
    for (i = 2; i < 1024; i++) {
        inverse->inverse = (unsigned int)(4294967296.0 / i);
        inverse->inverseSquare = (unsigned int)(8589934592.0 / (i * i));
        inverse++;
    }
    result = _t3dInitInvSqrtTable();
    if (result < 0)
        return result;
    to = t3dg_pMathVars->powersOfTwo;
    end = to + 11;
    to->power = 1;
    to->field_04 = 0;
    to->inverse = 1.0f;
    to++;
    power = 2;
    number = 1;
    value = 0.5f;
    while (to < end) {
        to->inverse = value;
        to->power = power;
        to->field_04 = number;
        value *= 0.5f;
        power += power;
        number += 2;
        to++;
    }
    return 1;
}
