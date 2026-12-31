#include <string.h>
#include "UI.h"

// 0x10001b40 -- which Windows this is, as a WINDOWS_ word
int __cdecl getWindowsVersionCode()
{
    OSVERSIONINFOA version;

    memset(&version, 0, sizeof(version));
    version.dwOSVersionInfoSize = sizeof(version);
    GetVersionExA(&version);
    switch (version.dwPlatformId) {
    case VER_PLATFORM_WIN32s:
        return WINDOWS_95;
    case VER_PLATFORM_WIN32_WINDOWS:
        switch (version.dwMinorVersion) {
        case 0:
            return WINDOWS_95;
        case 10:
            return WINDOWS_98;
        case 90:
            return WINDOWS_ME;
        }
        break;
    case VER_PLATFORM_WIN32_NT:
        switch (version.dwMajorVersion) {
        case 3:
            return WINDOWS_NT3;
        case 4:
            return WINDOWS_NT4;
        case 5:
            switch (version.dwMinorVersion) {
            case 0:
                return WINDOWS_2000;
            case 1:
                return WINDOWS_XP;
            }
            break;
        }
        break;
    }
    return WINDOWS_95;
}
