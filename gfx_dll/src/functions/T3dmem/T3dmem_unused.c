/* COMPILE_FLAGS: /O2 */
/* A function no code calls. The DLL has the texts of the advice in front of all of t3dAllocateMemory's (0x10081140), though a function's
   texts come out last one first: so the advice had a function of its own in front, which is also built into t3dAllocateMemory.
   The PPC client has it: st_write_mem_error_textfile. The linker drops this one, so the DLL has no code of it. */
#include "T3dmem.h"

void __cdecl unused_0x100f93d4(void)
{
    st_write_mem_error_textfile();
}
