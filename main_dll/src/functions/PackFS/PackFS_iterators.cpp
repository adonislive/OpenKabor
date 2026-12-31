// Two members of the iterators of the pack files' maps, of which the DLL has a copy. Both are inline in src\include\xtree.
// The pointer and the function here make the compiler write them out; the linker drops both.
#include "_PackFSData.h"

// 0x10012580 map A: iterator::operator* (the entry; map B's has the same code)
__declspec(selectany) std::map<unsigned long, Share<_PackFSData> >::reference
    (std::map<unsigned long, Share<_PackFSData> >::iterator::*g_writeOut_10012580)() const
    = &std::map<unsigned long, Share<_PackFSData> >::iterator::operator*;

// 0x10013c20 map B: iterator::operator++(int)
#pragma inline_depth(0)
void writeOut_10013c20(StdFileMap::iterator* it)
{
    (*it)++;
}
#pragma inline_depth()
