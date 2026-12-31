#include "_PackFSData.h"

// 0x10013d30 -- the assignment of Share<_PackFSData>: gives up the pack it had and shares other's from now on. The body is in _PackFSData.h.
// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
__declspec(selectany) Share<_PackFSData>& (Share<_PackFSData>::*g_writeOut_10013d30)(Share<_PackFSData>) = &Share<_PackFSData>::operator=;
