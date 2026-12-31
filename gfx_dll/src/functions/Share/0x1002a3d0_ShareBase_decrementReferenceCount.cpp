// 0x1002a3d0 ShareBase::decrementReferenceCount: one user less; when that was the last one, the object destroys itself.
// The body is in ShareBase.h.
// COMPILE_FLAGS: /O2
#include "ShareBase.h"

// The pointer makes the compiler write the inline function out; the linker drops the pointer.
__declspec(selectany) void (ShareBase::*g_writeOut_ShareBase_decrementReferenceCount)() = &ShareBase::decrementReferenceCount;
