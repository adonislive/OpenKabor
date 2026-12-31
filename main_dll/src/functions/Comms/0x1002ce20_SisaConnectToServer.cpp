#include <wchar.h>
#include "HostList.h"
#include "Comms.h"

// 0x1002ce20 SisaConnectToServer (the Mac client's name) -- connects to the server at sisa_address and sisa_port, unless there is a connection. When it
// returns false, warning has a text for the player
bool __cdecl SisaConnectToServer(wchar_t *warning)
{
    if (!hasActiveConnection()) {
        if (sisa_port == 0) {   // 0x1028cd64
            wcscpy(warning, eqText.strings[SISATEXT_NOHOST]);   // 0x1007ff60
            return false;
        }
        logMessage("about to connect to %s:%d", sisa_address, sisa_port);   // 0x1028ccc4, 0x1028cd64
        int error;
        if (!SisaServerConnect(sisa_address, sisa_port, &error)) {   // 0x1028ccc4, 0x1028cd64
            switch (error) {
            case 2:
                swprintf(warning, eqText.strings[SISATEXT_PATCH_FAILED]);   // 0x1007ff60
                break;
            case 1:
                swprintf(warning, eqText.strings[SISATEXT_CONNECT_FAILED]);   // 0x1007ff60
                break;
            }
            return false;
        }
    }
    return true;
}
