/* Functions no code calls. The C library's memmove (0x10042160) and its start code for a DLL (dllcrt0.obj, 0x10042495) stand between the code brought
   by 0x100338e0 (vswprintf, 0x100420e8) and by pqueue_insert 0x1003a340 (realloc, 0x1004263e). Only the library itself calls memmove, and only the
   linker names the start code; without these two functions both stand much further on (tried). So functions there named them.
   And the C library's zero-filled data has 0x1c bytes (0x102a6098) that no code uses, between crt0msg.obj's (0x102a6094) and unhandld.obj's (0x102a60b4):
   the size and the place of asctime.obj's buffer, which ctime brings; without the ctime here those 0x1c bytes are gone (tried).
   The linker drops them, so the DLL has no code of them; what they did beyond this, and their names, are not known. */
#include <string.h>
#include <time.h>

int __stdcall _DllMainCRTStartup(void *module, unsigned long reason, void *reserved);

void *__cdecl unused_0x10042160(void *to, const void *from, size_t length)
{
    return memmove(to, from, length);
}

void __cdecl unused_0x10042495(void)
{
    _DllMainCRTStartup(0, 0, 0);
}

char *__cdecl unused_0x102a6098(const time_t *when)
{
    return ctime(when);
}
