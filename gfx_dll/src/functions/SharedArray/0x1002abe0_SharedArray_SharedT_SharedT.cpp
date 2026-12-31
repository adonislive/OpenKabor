// 0x1002abe0 SharedArray<char>::SharedT::SharedT: takes over an array made with new; it has no user yet.
#include "SharedString.h"   // it has the constructor

// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
#pragma inline_depth(0)
inline void writeOut_SharedArray_SharedT_SharedT(char* aT)
{
    SharedArray<char>::SharedT s(aT, 0);
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_SharedArray_SharedT_SharedT)(char*) = writeOut_SharedArray_SharedT_SharedT;
