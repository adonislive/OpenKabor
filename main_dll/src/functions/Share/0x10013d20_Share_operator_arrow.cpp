#include "_PackFSData.h"

// 0x10013d20 -- operator-> of Share<_PackFSData>: the shared object. The body is in Share.h.
// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
__declspec(selectany) _PackFSData* (Share<_PackFSData>::*g_writeOut_10013d20)() const = &Share<_PackFSData>::operator->;
