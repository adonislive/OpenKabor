#include "_PackFSData.h"

// 0x10013620 -- the destructor of the holder of a pack's map (Share<map>::SharedT): destroys the map, then the counted base. The body is in
// _PackFSData.h.
// 0x10013600, the deleting destructor, is made by the compiler in this file.
// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
#pragma inline_depth(0)
inline void writeOut_10013620(Share<StdFileMap>::SharedT* object)
{
    object->SharedT::~SharedT();
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_10013620)(Share<StdFileMap>::SharedT*) = writeOut_10013620;
