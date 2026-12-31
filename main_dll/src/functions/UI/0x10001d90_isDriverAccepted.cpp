#include <stdio.h>
#include <wchar.h>
#include "UI.h"

// 0x10001d90 -- compares the display adapter's driver with the two that drivers.txt has for the adapter and this Windows. Returns false when it
// is neither of them and the player hasn't turned the warning off (DriverScreenIgnore in eqclient.ini); true also when drivers.txt lacks one
// of the two. The four texts are filled in: the two drivers from drivers.txt, the driver's version and the adapter's description, both from
// eqhardware.ini.
// Mistakes of the DLL: it makes the keys for the chosen adapter but reads the version and the two ids of adapter 0; and for
// Windows 95 and NT the variable system is never set
bool __cdecl isDriverAccepted(wchar_t *driver1, wchar_t *driver2, wchar_t *version, wchar_t *description)
{
    wchar_t wide[0x600];
    char vendor[0x200];
    char device[0x200];
    char text[0x600];
    char key[0x20];
    char system[8];
    const wchar_t *adapter;
    int count, i;

    count = GetPrivateProfileIntA("Video", "NumAdapters", 0, ".\\eqhardware.ini");
    switch (getWindowsVersionCode()) {
    case WINDOWS_98:
        sprintf(system, "98");
        break;
    case WINDOWS_ME:
        sprintf(system, "ME");
        break;
    case WINDOWS_2000:
        sprintf(system, "2K");
        break;
    case WINDOWS_XP:
        sprintf(system, "XP");
        break;
    }
    if (count != 1) {
        adapter = adapterDescriptions[chosenAdapter];   // 0x100678e8, 0x10067968
        for (i = 0; i < count; i++) {
            sprintf(key, "Description%d", i);
            GetPrivateProfileStringA("Video", key, "*NULL*", text, 0x600, ".\\eqhardware.ini");
            wcscpy(wide, IncommingConvert(text));
            if (wcscmp(wide, adapter) == 0)
                break;
        }
        if (i == count)
            i = 0;
    }
    else
        i = 0;
    sprintf(key, "Description%d", i);
    GetPrivateProfileStringA("Video", key, "*NULL*", text, 0x600, ".\\eqhardware.ini");
    wcsncpy(description, IncommingConvert(text), 0x200);
    sprintf(key, "DriverVersion%d", i);
    GetPrivateProfileStringA("Video", "DriverVersion0", "*NULL*", text, 0x600, ".\\eqhardware.ini");
    wcsncpy(version, IncommingConvert(text), 0x200);
    sprintf(key, "VendorId%d", i);
    GetPrivateProfileStringA("Video", "VendorId0", "*NULL*", vendor, 0x200, ".\\eqhardware.ini");
    sprintf(key, "DeviceId%d", i);
    GetPrivateProfileStringA("Video", "DeviceId0", "*NULL*", device, 0x200, ".\\eqhardware.ini");
    ConfigFile reader("drivers.txt", 1);
    _snprintf(text, 0x200, "[%s][%s][%s][DRIVER 1]", vendor, device, system);
    wcscpy(driver1, reader.getConfigText(text) ? reader.getConfigText(text) : emptyWideText);   // 0x1005e12c
    _snprintf(text, 0x200, "[%s][%s][%s][DRIVER 2]", vendor, device, system);
    wcscpy(driver2, reader.getConfigText(text) ? reader.getConfigText(text) : emptyWideText);   // 0x1005e12c
    swprintf(wide, driver1);
    wcscat(wide, driver2);
    wcscat(wide, version);
    if (*driver1 != 0) {
        GetPrivateProfileStringA("Defaults", "DriverScreenIgnore", "FALSE", text, 0x600, ".\\eqclient.ini");
        if (wcsstr(version, driver1) == 0 && wcsstr(version, driver2) == 0) {
            if (wcscmp(wide, IncommingConvert(text)) == 0)
                return true;
            return false;
        }
    }
    return true;
}
