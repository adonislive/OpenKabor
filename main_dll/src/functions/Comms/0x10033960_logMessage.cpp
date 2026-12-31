#include "Comms.h"

// 0x10033960 -- does nothing: Comms, DllMain and Fonts call it with their log texts, which go nowhere. The same code as list_destroy (the file next to
// this one); the linker keeps one copy for both. Inline, as list_destroy: an ordinary empty function would be merged with 0x10023510 ($E7), but the DLL
// has the two apart (tried). The pointer below makes the compiler write it out; the linker drops the pointer, because nothing uses it
inline void __cdecl logMessage(const char *format, ...)
{
}
__declspec(selectany) void (__cdecl *g_writeOut_10033960b)(const char *, ...) = logMessage;
