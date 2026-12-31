#include "Comms.h"

// 0x1002d210 -- signs in without the login screen, at a login server of eqhost.txt. Returns true when the server accepts
bool __cdecl attemptLoginWithCredentials(const wchar_t *name, const wchar_t *password, const wchar_t *server)
{
    if (SisaOpenComms(L"login") && SisaTransparentLogin(name, password, server))
        return true;
    return false;
}
