#include "_PackFSData.h"

// 0x10013f70 -- the constructor of the holder of a pack's list of files (SharedArray<_PackFileKey>::SharedT), which has no user yet. The body is in
// _PackFSData.h.
// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
#pragma inline_depth(0)
inline void writeOut_10013f70(_PackFileKey* keys)
{
    SharedArray<_PackFileKey>::SharedT s(keys, 0);
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_10013f70)(_PackFileKey*) = writeOut_10013f70;
