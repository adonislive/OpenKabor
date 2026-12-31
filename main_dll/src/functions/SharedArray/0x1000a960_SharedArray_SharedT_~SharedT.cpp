// COMPILE_FLAGS: /O2
#include "SharedArray.h"

// 0x1000a960 -- the destructor of the holder of an array of characters (SharedArray<char>::SharedT): frees the characters, then destroys the counted
// base. The same code as eqgfx 0x1002a5c0 and eqgame 0x004d6a79.
// 0x1000a940, the deleting destructor, is made by the compiler in this file. It also writes 0x1000a9d0 out here, the destructor of ShareBase.
// Inline, as in eqgfx (there PackFile::open 0x10082d90 has a copy too, and the linker keeps the one that comes first).
template<>
inline SharedArray<char>::SharedT::~SharedT()
{
    delete[] array;
}

// The pointer makes the compiler write it out; the linker drops the pointer.
#pragma inline_depth(0)
inline void writeOut_1000a960(SharedArray<char>::SharedT* object)
{
    object->SharedT::~SharedT();
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_1000a960)(SharedArray<char>::SharedT*) = writeOut_1000a960;
