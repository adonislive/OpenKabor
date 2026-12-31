/* 0x100710c0 CXStrCache_StaticInit (eqgame's name): the start-up code calls it: from now on strings no longer used are kept in lists for the
   next ones, until the exit. */
// COMPILE_FLAGS: /O2
#include <stdlib.h>
#include "CXStr.h"

void __cdecl CXStrCache_AtexitDestructor();   /* 0x100710e0 */

void __cdecl CXStrCache_StaticInit()
{
    CXStrSingleton::active++;   /* 0x10646584 */
    atexit(CXStrCache_AtexitDestructor);
}

#pragma data_seg(".CRT$XCU")
static void (__cdecl* CXStrCache_InitSlot)() = CXStrCache_StaticInit;   /* 0x100da010, in the table of functions the start-up code calls */
#pragma data_seg()
