/* Functions no code calls. The C library's strncmp (0x100420b0) stands between the code brought by 0x10030320 (srand, 0x10042074) and by 0x100338e0
   (vswprintf, 0x100420e8). The DLL's only call to it is the library's own __heap_select (heapinit.obj, 0x10042c53), much further on; without the first
   function here strncmp stands that far on too (tried). So a function between 0x10030320 and 0x100338e0 named it.
   The second one, with sscanf, adds nothing to input.obj's place: Comms_unused.c, earlier in the order, asks for sscanf first. Without it the linker
   keeps a_cmp.obj's copy of _strncnt (0x1004ce9a) instead of the DLL's, a_map.obj's (0x1004beca) (tried; see object_order.txt's first lines).
   The linker drops them, so the DLL has no code of them; what they did beyond this, and their names, are not known. */
#include <stdio.h>
#include <string.h>

int unused_0x100420b0(const char *a, const char *b, size_t length)
{
    return strncmp(a, b, length);
}

int unused_0x1005d940(const char *text, int *number)
{
    return sscanf(text, "%d", number);
}
