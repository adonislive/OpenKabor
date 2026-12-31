// COMPILE_FLAGS: /O2
/* Functions no code calls. The linker keeps an import's name (CreateFileW 0x100ce5d8, RegCloseKey 0x100ce8e4) where it first met it, also when
   the function that used it is dropped, and it sorts the import table (0x100c7000) before it drops what only such functions used. The DLL has
   CreateFileW between _lopen (0x10072590) and GetLastError (0x100756d0), and RegCloseKey as the only registry call our own code used; and
   the order of its table comes out only with 14 more imports here: 4 of KERNEL32, 5 of USER32, 2 of GDI32 and 3 of ADVAPI32.
   Which ones they were, what the functions did and their names are not known: the calls below only stand for them. */
#include <windows.h>

void unused_0x100ce5d8()
{
    CreateFileW(0, 0, 0, 0, 0, 0, 0);
    GetWindowsDirectoryA(0, 0);
    MulDiv(0, 0, 0);
    lstrlenA(0);
    lstrcpyA(0, 0);
}

void unused_0x100ce8e4()
{
    RegCreateKeyExA(0, 0, 0, 0, 0, 0, 0, 0, 0);
    RegOpenKeyExA(0, 0, 0, 0, 0);
    RegSetValueExA(0, 0, 0, 0, 0, 0);
    RegCloseKey(0);
}

void unused_0x100c7000()
{
    RegisterClassA(0);
    CreateWindowExA(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    ShowWindow(0, 0);
    DestroyWindow(0);
    UnregisterClassA(0, 0);
    GetTextExtentPoint32A(0, 0, 0, 0);
    GetGlyphOutlineA(0, 0, 0, 0, 0, 0, 0);
}
