/* 0x100813c0 DllMain: Windows calls it, through the C library's _DllMainCRTStartup 0x100bb193, when a program loads or lets go of the DLL, and
   for each of its threads. It does nothing and gives TRUE. Which file it was in is not known. */
#include <windows.h>

BOOL WINAPI DllMain(HINSTANCE module, DWORD reason, LPVOID reserved)
{
    return TRUE;
}
