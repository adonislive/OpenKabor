/* A function no code calls. The name FlushFileBuffers (0x100546b6) stands in the DLL between SetEvent (0x100546aa), which uevent_signal 0x1003cae0
   brings, and ReadFile (0x100546ca), which serial_rx_fill 0x1003d1d0 brings, but only the C library uses it. So a function between those two used it;
   eqgame.exe (TAKPv0.1) has the same case after its uevent_signal (0x005641a0).
   The linker drops it, so the DLL has no code of it; what it did beyond this, and its name, are not known. */
#include <windows.h>

int unused_0x100546b6(HANDLE file)
{
    return FlushFileBuffers(file);
}
