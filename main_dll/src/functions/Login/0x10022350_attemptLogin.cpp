#include "Login.h"

// 0x10022350 -- connects to the server that SisaOpenComms chose and sends name and password. Returns false without a password or a connection
bool __cdecl attemptLogin(const wchar_t *name, const wchar_t *password)
{
    if (wcslen(password) == 0)
        return false;
    if (loginScreen == SCREEN_LOGIN)   // 0x10058650
        showStatusMessage(eqText.strings[CONNECT_LOGIN]);   // 0x1007ff60
    if (!SisaConnectToServer(sisaScratchBuffer)) {   // 0x101eb590
        showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
        return false;
    }
    if (loginScreen == SCREEN_LOGIN)   // 0x10058650
        showStatusMessage(eqText.strings[LOGIN_QUEUE]);   // 0x1007ff60
    SisaSendLoginRequest(name, password, 0, 0);
    return true;
}
