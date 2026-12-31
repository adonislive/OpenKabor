/* Functions no code calls. The DLL's Rich record counts 177 C objects of the C library, 7 more than its code and the other dropped functions bring; and
   the import table (0x1004f000) has its order only with one more import of KERNEL32 that comes from a late piece of the library (see Hardware_unused.c).
   _wfopen brings 3 objects and that import (CreateFileW); the other four functions bring one object each and no import.
   Without unused_wcsspn the DLL comes out the same; it is here for the count of 177 (tried).
   Which functions they were, and where they stood, is not known. The names here only stand for them: any others of the library that bring as many objects,
   no data and one import as late give the same bytes (tried with wcscspn and _wcsrev). They stand here because the library's other code keeps its
   order with them at this place.
   The linker drops them, so the DLL has no code of them; what they did, and their names, are not known. */
#include <stdio.h>
#include <wchar.h>

FILE *unused_0x1004f058_wfopen(const wchar_t *name)
{
    return _wfopen(name, L"r");
}

wchar_t *unused_wcsrchr(wchar_t *text)
{
    return wcsrchr(text, L'.');
}

wchar_t *unused_wcsncat(wchar_t *to, const wchar_t *from, size_t length)
{
    return wcsncat(to, from, length);
}

wchar_t *unused_wcspbrk(wchar_t *text, const wchar_t *set)
{
    return wcspbrk(text, set);
}

size_t unused_wcsspn(const wchar_t *text, const wchar_t *set)
{
    return wcsspn(text, set);
}
