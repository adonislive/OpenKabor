/* 0x1007b320 t3dFix16Sqrt: the square root of a 16.16 number, at most about 1.5 steps of 1 / 65536 off: a first value from the table by
   its 12 top bits, then one round of Newton's method; a number under 0x1000 straight from the table. FIX16_MIN for a negative number.
   Neither the DLL nor eqgame calls it. */
#include "Fix16.h"
#include "Fix16asm.h"

int t3dFix16Sqrt(int x)
{
    unsigned int bit, shift, root;
    int top;

    if (x == 0)
        return 0;
    if (x < 0)
        return FIX16_MIN;
    for (bit = 30; bit > 11; bit--)
        if (x & (1 << bit))
            break;
    shift = bit - 11;
    top = x >> shift;
    if (top > 0xfff)
        return FIX16_MIN;
    if (bit <= 14) {
        if (shift & 1)
            root = t3dg_pMathVars->sqrtTwiceTable[top] >> (7 - (bit >> 1));
        else
            root = t3dg_pMathVars->sqrtTable[top] >> (7 - (bit >> 1));
    } else {
        if (shift & 1)
            root = t3dg_pMathVars->sqrtTwiceTable[top] << ((bit >> 1) - 7);
        else
            root = t3dg_pMathVars->sqrtTable[top] << ((bit >> 1) - 7);
    }
    if (bit > 11)
        root -= fix16Div(fix16Mult(root, root) - x, root + root);
    return root;
}
