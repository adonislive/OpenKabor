// The destructor of SharedArray<char> is as in the file of 0x10013e80, so that this object file's copy of ~SharedT is the DLL's too:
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

// 0x10013e40 -- the constructor of the holder of a pack (Share<_PackFSData>::SharedT), which has no user yet. The body is in Share.h.
// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
#pragma inline_depth(0)
inline void writeOut_10013e40(_PackFSData* data)
{
    Share<_PackFSData>::SharedT s(data);
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_10013e40)(_PackFSData*) = writeOut_10013e40;
