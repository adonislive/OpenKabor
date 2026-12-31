// COMPILE_FLAGS: /O2
#include "ShareBase.h"

// 0x10009fa0 -- one user less; when the last one goes, the object is destroyed. The body is in ShareBase.h. The same code as eqgfx 0x1002a3d0.
// The pointer makes the compiler write the inline function out; the linker drops the pointer.
__declspec(selectany) void (ShareBase::*g_writeOut_10009fa0)() = &ShareBase::decrementReferenceCount;
