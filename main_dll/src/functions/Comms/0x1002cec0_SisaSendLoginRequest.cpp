#include <string.h>
#include <wchar.h>
#include "ConfigFile.h"
#include "Comms.h"
#include "Screens.h"

struct LoginCredentials {               // 0x28 bytes, what goes encrypted
    char name[20];
    char password[20];
};

// 0x1002cec0 SisaSendLoginRequest (the Mac client's name) -- sends name and password, encrypted, with the server's name ("none" for 0), whether the
// login goes without the login screen, and the language. For the account screens the message is SISAMSG_OPTION_LOGIN. The name "new" asks for a new
// account instead
void __cdecl SisaSendLoginRequest(const wchar_t *name, const wchar_t *password, const wchar_t *server, int transparent)
{
    if (wcsicmp(name, L"new") == 0) {
        int command = SISAMSG_NEW_ACCOUNT;
        connection_send(sisa_server, (const char *)&command, 2, 1, 1);   // 0x1028ccbc
        return;
    }

    LoginCredentials login;
    wchar_t lower[20];
    LoginCredentials plain;
    char encrypted[sizeof(LoginCredentials)];

    wcscpy(sisa_current_handle, name);   // 0x1022b714
    wcscpy(lower, name);
    wcslwr(lower);
    wcscpy(accountPassword, password);   // 0x1022c96c
    strncpy(login.password, OutgoingConvert(password), 17);
    strncpy(login.name, OutgoingConvert(lower), 20);
    plain = login;   // the bytes need this copy
    encryptData(&plain, encrypted, sizeof(encrypted));
    if (screenAfterLogin != SCREEN_CHANGE_ACCOUNT && screenAfterLogin != SCREEN_CANCEL_ACCOUNT   // 0x1005877c
        && screenAfterLogin != SCREEN_ACCOUNT_HISTORY && screenAfterLogin != SCREEN_EDIT_BILLING   // 0x1005877c
        && screenAfterLogin != SCREEN_BILLING_LEGENDS && screenAfterLogin != SCREEN_BILLING_EQ)   // 0x1005877c
        pack_begin(SISAMSG_LOGIN);
    else
        pack_begin(SISAMSG_OPTION_LOGIN);
    pack_bytes(encrypted, sizeof(encrypted));
    if (server != 0)
        pack_string(OutgoingConvert(server));
    else
        pack_string(OutgoingConvert(L"none"));
    pack_long(transparent);
    pack_long(getConfigFileReader(true, "eqfecfg.cfg")->language);
    connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
}
