// COMPILE_FLAGS: /O2
#include "Share.h"

// 0x1000aa60 -- the destructor of Share<_PackFSData>: gives the shared object up. The body is in Share.h. The destructors of FilePath and PackName
// have the same code, and the linker keeps one copy. The same code as eqgfx 0x10085270.
// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
#pragma inline_depth(0)
inline void writeOut_1000aa60(Share<_PackFSData>* object)
{
    object->Share<_PackFSData>::~Share();
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_1000aa60)(Share<_PackFSData>*) = writeOut_1000aa60;
