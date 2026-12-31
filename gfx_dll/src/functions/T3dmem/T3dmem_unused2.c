/* COMPILE_FLAGS: /O2 */
/* Functions no code calls. The DLL has the C library's unlink (0x100baaaa) in front of exit (0x100baadf), though t3dAllocateMemory
   0x10081140 uses exit first; it has ___crtCompareStringA (0x100c17cf) and strcmp (0x100c1a50) earlier than its own code brings them, with the
   names of CompareStringA and CompareStringW (0x100cf1a2, 0x100cf1b4) in the order of the wide text's compare; and __allshl (0x100c5270),
   which sscanf's code brings, in front of ___crtMessageBoxA (0x100c528f): so functions in front of t3dAllocateMemory deleted a file, compared
   wide and plain texts and read numbers from a text.
   The linker drops them, so the DLL has no code of them; what they did beyond this, and their names, are not known. */
#include <io.h>
#include <stdio.h>
#include <string.h>

int __cdecl unused_0x100cf1a2(const wchar_t* a, const wchar_t* b)
{
    return wcscoll(a, b);
}

int __cdecl unused_0x100c17cf(const char* a, const char* b)
{
    return strcoll(a, b);
}

int __cdecl unused_0x100c5270(const char* text, int* number)
{
    return sscanf(text, "%d", number);
}

int __cdecl unused_0x100baaaa(const char* name)
{
    return _unlink(name);
}
