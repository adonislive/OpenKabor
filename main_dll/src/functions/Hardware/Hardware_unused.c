/* Functions no code calls. The linker keeps an import's name where it first met it, also when the function that used it is dropped, and it sorts the
   import table before it drops what only such functions used.
   The name GetCurrentProcess (0x10054560) stands in the DLL between GetSystemInfo (0x10054550), which 0x1002fff0 brings, and QueryPerformanceCounter
   (0x10054574), which 0x100333e0 brings, but only the C library uses it (crt0dat.obj's doexit). So a function between those two used it.
   And the DLL's Rich record counts 192 imports, 14 more than its code and the C library bring, and the import table (0x1004f000) has its order only with
   that many more. Here are 13 of them: 7 of KERNEL32, one of them before GetCurrentProcess, and 6 of USER32; the last one is in Errors_unused.c.
   Only their total is certain: by a model of the linker's sort a few other splits between the DLLs fit too; this one needs the least from the C library.
   Which imports they were is not known. All names here but GetCurrentProcess only stand for them: others of the same DLL that nothing else
   uses give the same import table. But with four other names of KERNEL32 in the place of GetComputerNameA (GetProfileIntA is one) the linker keeps the
   other copy of _strncnt (see object_order.txt's first lines).
   The linker drops the functions, so the DLL has no code of them; what they did, and their names, are not known. */
#include <windows.h>

int unused_0x10054560(DWORD priority)
{
    return SetPriorityClass(GetCurrentProcess(), priority);
}

void unused_0x1004f058(HANDLE process, DWORD *mask, DWORD *systemMask, FILETIME *times, char *text, DWORD size)
{
    GetProcessAffinityMask(process, mask, systemMask);
    SetProcessAffinityMask(process, *mask);
    GetProcessTimes(process, times, times + 1, times + 2, times + 3);
    GetSystemDirectoryA(text, size);
    GetWindowsDirectoryA(text, size);
    GetComputerNameA(text, &size);
}

void unused_0x1004f1f0(HWND window, DEVMODEA *mode, char *text)
{
    EnumDisplaySettingsA(0, 0, mode);
    ChangeDisplaySettingsA(mode, 0);
    SystemParametersInfoA(0, 0, text, 0);
    GetWindowTextA(window, text, 260);
    GetClassNameA(window, text, 260);
    EnableWindow(window, 0);
}
