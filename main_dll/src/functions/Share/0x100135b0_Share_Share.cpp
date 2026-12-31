#include "_PackFSData.h"

// 0x100135b0 -- the constructor of Share for the map of the files in a pack, whose first user it becomes. The body is in Share.h.
// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
#pragma inline_depth(0)
inline void writeOut_100135b0(Share<StdFileMap>* object, StdFileMap* files)
{
    object->Share<StdFileMap>::Share(files);
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_100135b0)(Share<StdFileMap>*, StdFileMap*) = writeOut_100135b0;
