/* 0x1007bde0 _t3dFreeMathGlobals (named as in the Mac and PPC clients, t3dFreeTrigonometryTable here before): frees the tables of the
   math functions; t3dCleanUpLibrary 0x10080d30 calls it. */
#include "Fix16.h"

void t3dFreeMemory(void* memory);                    /* 0x100813a0 */

void _t3dFreeMathGlobals(void)
{
    t3dFreeMemory(t3dg_pMathVars);
    t3dg_pMathVars = 0;
}
