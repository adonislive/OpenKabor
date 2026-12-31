/* COMPILE_FLAGS: /O2 */
/* Functions no code calls. The DLL has the C library's 64-bit multiplication (0x100ba8f0), asin (0x100ba930) and 64-bit division
   (0x100baa00) between the code brought by the exception pieces of ArrayClass2 (0x100ba80e) and by t3dAllocateMemory 0x10081140 (0x100baaaa),
   and none of its code calls them there: so functions here did.
   The linker drops them, so the DLL has no code of them; what they did beyond this, and their names, are not known. */
#include <math.h>

__int64 __cdecl unused_0x100ba8f0(__int64 a, __int64 b)
{
    return a * b;
}

double __cdecl unused_0x100ba930(double x)
{
    return asin(x);
}

__int64 __cdecl unused_0x100baa00(__int64 a, __int64 b)
{
    return a / b;
}
