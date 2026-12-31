/* A function no code calls. The C library's mbstowcs (0x10041dab) stands between the code brought by 0x1002bb40 (wcstombs, 0x10041b70) and by 0x1002bb60
   (fwscanf, 0x10041f08). The DLL's only call to it is the library's own wcsftime (0x10041645); without this function mbstowcs stands far behind (tried).
   So a function between those two named it.
   The linker drops it, so the DLL has no code of it; what it did beyond this, and its name, are not known. */
#include <stdlib.h>

size_t unused_0x10041dab(wchar_t *wide, const char *text, size_t length)
{
    return mbstowcs(wide, text, length);
}
