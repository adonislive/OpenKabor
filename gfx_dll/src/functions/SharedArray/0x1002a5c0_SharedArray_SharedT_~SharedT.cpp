// COMPILE_FLAGS: /O2
// 0x1002a5c0 SharedArray<char>::SharedT::~SharedT: frees the characters; that comes when the last user has let go.
// The same function as eqgame 0x004d6a79.
// 0x1002a5a0 is this file's compiler-made deleting destructor. The type record 0x100f9ac8 comes from open 0x10082d90.
#include "SharedArray.h"

// Inline, as open's copy: the linker keeps one of the two, the one that comes first.
template<>
inline SharedArray<char>::SharedT::~SharedT()   // 0x1002a5c0
{
    delete[] array;
}

// The pointer makes the compiler write it out; the linker drops the pointer.
#pragma inline_depth(0)
inline void writeOut_SharedArray_SharedT_destructor(SharedArray<char>::SharedT* object)
{
    object->SharedT::~SharedT();
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_SharedArray_SharedT_destructor)(SharedArray<char>::SharedT*) = writeOut_SharedArray_SharedT_destructor;
