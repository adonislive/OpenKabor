#include "SharedString.h"

// Depth 2 (eqgfx's 0x10085320): the count-down is expanded in this destructor's own copy, and called where the destructor is expanded inside
// another one.
#pragma inline_depth(2)
template<>
inline SharedArray<char>::~SharedArray()
{
    if (shared)
        shared->decrementReferenceCount();   // 0x10009fa0
}
#pragma inline_depth()

#include "_PackFSData.h"

// 0x10013e80 -- the destructor of the holder of a pack (Share<_PackFSData>::SharedT): destroys the pack it holds, then the counted base. As eqgfx
// 0x10085320. The body is in _PackFSData.h.
// 0x10013e60, the deleting destructor, is made by the compiler in this file.
// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
#pragma inline_depth(0)
inline void writeOut_10013e80(Share<_PackFSData>::SharedT* object)
{
    object->SharedT::~SharedT();
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_10013e80)(Share<_PackFSData>::SharedT*) = writeOut_10013e80;
