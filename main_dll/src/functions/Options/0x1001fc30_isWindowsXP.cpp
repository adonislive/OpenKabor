#include "Options.h"

// 0x1001fc30 -- true on Windows XP (version 5.1)
bool __cdecl isWindowsXP()
{
    OSVERSIONINFOA version;

    memset(&version, 0, sizeof(version));
    version.dwOSVersionInfoSize = sizeof(version);
    GetVersionExA(&version);
    if (version.dwMajorVersion == 5 && version.dwMinorVersion == 1)
        return true;
    return false;
}
