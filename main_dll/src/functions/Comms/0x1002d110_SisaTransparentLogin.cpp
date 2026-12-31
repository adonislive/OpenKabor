#include "Comms.h"
#include "UI.h"

// 0x1002d110 SisaTransparentLogin (the DLL's own log text) -- signs in without the login screen and waits for the answer. Returns true when the server
// accepts; otherwise sisaScratchBuffer has a text for the player. Keys and clicks are lost meanwhile. Mistake of the DLL: the memory of their events is
// never freed
bool __cdecl SisaTransparentLogin(const wchar_t *name, const wchar_t *password, const wchar_t *server)
{
    if (!SisaConnectToServer(sisaScratchBuffer)) {   // 0x101eb590
        logMessage("Check sisaScratchBuffer entering SisaTransparentLogin");
        return false;
    }
    SisaSendLoginRequest(name, password, server, 1);
    while (1) {
        if (screenSurface != 0)   // 0x1005e1b0
            event_get();
        switch (SisaLoginMsgLoop()) {
        case 0:
            break;
        case SISAMSG_LOGIN_ACCEPTED:
        case SISAMSG_LOGIN_OEM:
        case SISAMSG_TRANSFER:
            return true;
        default:
            return false;
        }
    }
}
