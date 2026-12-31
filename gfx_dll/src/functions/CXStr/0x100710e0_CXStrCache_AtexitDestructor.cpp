/* 0x100710e0 CXStrCache_AtexitDestructor (eqgame's name): called at the exit: frees the unused strings; strings that end later are freed at
   once. */
// COMPILE_FLAGS: /O2
#include "CXStr.h"

void __cdecl CXStrCache_FreeAll();   /* 0x10070fa0 */

void __cdecl CXStrCache_AtexitDestructor()
{
    CXStrSingleton::active--;   /* 0x10646584 */
    CXStrCache_FreeAll();
}
