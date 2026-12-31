#include "_PackFSData.h"

// 0x10013c80 -- the assignment of Share for a pack's map: gives up the map it had and shares other's from now on. The body is in _PackFSData.h.
// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
__declspec(selectany) Share<StdFileMap>& (Share<StdFileMap>::*g_writeOut_10013c80)(Share<StdFileMap>) = &Share<StdFileMap>::operator=;
