#include "rdplib.h"

// 0x10033960 -- does nothing. The DLL has one copy for list_destroy and logMessage: both are inline functions, whose copies the linker merges with
// each other, but never with an ordinary function such as the empty start-up function 0x10023510 (tried). The callers see only rdplib.h's plain
// declaration, so they keep their calls. The pointer below makes the compiler write the copy out; the linker drops the pointer.
inline void __cdecl list_destroy(list_t *list) throw()
{
}

__declspec(selectany) void (__cdecl *g_writeOut_10033960)(list_t *) = list_destroy;