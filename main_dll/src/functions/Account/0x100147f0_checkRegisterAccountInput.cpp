#include "Account.h"

// 0x100147f0 -- checks the third registration page: chat handle, station name and password need 4 characters or more of A-Z, a-z, 0-9 and '_' (the
// handle also '-'), and the password must be there twice. When it returns false, the reason is in sisaScratchBuffer
bool __cdecl checkRegisterAccountInput()
{
    unsigned int i;
    wchar_t character;

    if (!editingRegistration) {   // 0x101c06bc
        clearIfOnlySpaces(accountRegistration.handle);   // 0x10292e18
        clearIfOnlySpaces(accountRegistration.stationName);   // 0x10292e18
        clearIfOnlySpaces(accountRegistration.stationPassword);   // 0x10292e18
        clearIfOnlySpaces(stationPasswordAgain);   // 0x1005e744
        wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_REG_ERROR]);   // 0x101eb590, 0x1007ff60
        if (strlen(accountRegistration.handle) < 4) {   // 0x10292e18
            wcscat(sisaScratchBuffer, eqText.strings[SISATEXT_REG_HANDLE_ERROR]);   // 0x101eb590, 0x1007ff60
            return false;
        }
        for (i = 0; i < strlen(accountRegistration.handle); i++) {   // 0x10292e18
            character = accountRegistration.handle[i];   // 0x10292e18
            if (!isalpha(character) && !isdigit(character) && character != L'_' && character != L'-') {
                wcscat(sisaScratchBuffer, eqText.strings[SISATEXT_REG_HANDLE_ERROR]);   // 0x101eb590, 0x1007ff60
                return false;
            }
        }
        wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_REG_ERROR]);   // 0x101eb590, 0x1007ff60
        if (strlen(accountRegistration.stationName) < 4) {   // 0x10292e18
            wcscat(sisaScratchBuffer, eqText.strings[SISATEXT_REG_STATION_NAME_ERROR]);   // 0x101eb590, 0x1007ff60
            return false;
        }
        for (i = 0; i < strlen(accountRegistration.stationName); i++) {   // 0x10292e18
            character = accountRegistration.stationName[i];   // 0x10292e18
            if (!isalpha(character) && !isdigit(character) && character != L'_') {
                wcscat(sisaScratchBuffer, eqText.strings[SISATEXT_REG_STATION_NAME_ERROR]);   // 0x101eb590, 0x1007ff60
                return false;
            }
        }
        if (!editingRegistration) {   // always true here; the DLL tests it a second time. 0x101c06bc
            wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_REG_ERROR]);   // 0x101eb590, 0x1007ff60
            if (strlen(accountRegistration.stationPassword) < 4) {   // 0x10292e18
                wcscat(sisaScratchBuffer, eqText.strings[SISATEXT_REG_STATION_PASSWORD_ERROR]);   // 0x101eb590, 0x1007ff60
                return false;
            }
            for (i = 0; i < strlen(accountRegistration.stationPassword); i++) {   // 0x10292e18
                character = accountRegistration.stationPassword[i];   // 0x10292e18
                if (!isalpha(character) && !isdigit(character) && character != L'_') {
                    wcscat(sisaScratchBuffer, eqText.strings[SISATEXT_REG_STATION_PASSWORD_ERROR]);   // 0x101eb590, 0x1007ff60
                    return false;
                }
            }
        }
        if (strcmp(accountRegistration.stationPassword, stationPasswordAgain) != 0) {   // 0x10292e18, 0x1005e744
            wcscat(sisaScratchBuffer, eqText.strings[SISATEXT_REG_STATION_DUPE_ERROR]);   // 0x101eb590, 0x1007ff60
            return false;
        }
    }
    return true;
}
