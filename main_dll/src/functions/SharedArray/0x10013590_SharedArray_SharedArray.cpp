#include "SharedArray.h"

// 0x10013590 -- the copy constructor of SharedArray<char>: one more user of the array. The body is in SharedArray.h. As eqgfx 0x1002a6f0.
// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
#pragma inline_depth(0)
inline void writeOut_10013590(SharedArray<char>* object, const SharedArray<char>& other)
{
    object->SharedArray<char>::SharedArray(other);
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_10013590)(SharedArray<char>*, const SharedArray<char>&) = writeOut_10013590;
