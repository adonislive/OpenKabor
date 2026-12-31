/* 0x1005f310 isMMXSupported: 1 when the processor has MMX, else 0. */
// COMPILE_FLAGS: /O2
#include "Render.h"
#include "Cpuid.h"

/* the result is the eax the assembly leaves (VC6 warns C4035: no return value) */
int isMMXSupported(void)
{
    CPU_MMX_TO_EAX
}
