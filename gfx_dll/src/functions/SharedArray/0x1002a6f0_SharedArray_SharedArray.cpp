// 0x1002a6f0 the copy constructor of SharedArray<char>, and of Share<_PackFSData>, which has the same code: points to what the other one points
// to and counts one user more. The bodies are in SharedArray.h and Share.h.
// The same code as eqgame 0x00567c70 (functions/SharedPointer/0x00567c70_SharedPointer_incrementReferenceCount.cpp).
#include "SharedArray.h"
#include "Share.h"

// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointers make the compiler write them
// out; the linker drops the pointers. Share's copy is here because addFileSystem (0x100825d0) calls it.
#pragma inline_depth(0)
inline SharedArray<char> writeOut_SharedArray_SharedArray(const SharedArray<char>& other)
{
    return SharedArray<char>(other);
}
inline Share<_PackFSData> writeOut_Share_copy(const Share<_PackFSData>& other)
{
    return Share<_PackFSData>(other);
}
#pragma inline_depth()
__declspec(selectany) SharedArray<char> (*g_writeOut_SharedArray_SharedArray)(const SharedArray<char>&) = writeOut_SharedArray_SharedArray;
__declspec(selectany) Share<_PackFSData> (*g_writeOut_Share_copy)(const Share<_PackFSData>&) = writeOut_Share_copy;
