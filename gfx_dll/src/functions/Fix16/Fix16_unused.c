/* COMPILE_FLAGS: /O2 */
/* A function no code calls. The DLL has the two constants of the square roots (0x100c7798, 0x100c77a0) in front of the one of
   _t3dInitCosineSineTables 0x1007ba10, though _t3dInitMathGlobals 0x1007bc50 uses them: so the square roots had a function of their
   own in front, which is also built into 0x1007bc50. The PPC client has it: _t3dInitSqrtTable, with these two tables and factors,
   called by _t3dInitMathGlobals. The linker drops this one, so the DLL has no code of it. */
#include <math.h>
#include "Fix16.h"

void __cdecl _t3dInitSqrtTable(void)
{
    unsigned int i;

    for (i = 0; i < 0x1000; i++) {
        t3dg_pMathVars->sqrtTable[i] = (unsigned short)(sqrt(i) * 1024.0);
        t3dg_pMathVars->sqrtTwiceTable[i] = (unsigned short)(sqrt(i << 1) * 512.0);
    }
}
