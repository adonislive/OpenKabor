#include "_PackFSData.h"

// 0x10013fb0 -- the destructor of the holder of a pack's list of files (SharedArray<_PackFileKey>::SharedT): frees the list, then destroys the
// counted base. The body is in _PackFSData.h. As eqgfx 0x10085450.
// 0x10013f90, the deleting destructor, is made by the compiler in this file.
// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
#pragma inline_depth(0)
inline void writeOut_10013fb0(SharedArray<_PackFileKey>::SharedT* object)
{
    object->SharedT::~SharedT();
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_10013fb0)(SharedArray<_PackFileKey>::SharedT*) = writeOut_10013fb0;
