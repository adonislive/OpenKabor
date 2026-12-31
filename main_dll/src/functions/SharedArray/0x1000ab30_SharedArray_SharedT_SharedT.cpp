#include "SharedString.h"   // it has the constructor

// 0x1000ab30 -- the constructor of the holder of an array of characters (SharedArray<char>::SharedT), which has no user yet. The same code as eqgfx
// 0x1002abe0.
// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
#pragma inline_depth(0)
inline void writeOut_1000ab30(char* aT)
{
    SharedArray<char>::SharedT s(aT, 0);
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_1000ab30)(char*) = writeOut_1000ab30;
