#include "Account.h"

// 0x10014630 -- checks the first registration page: names, address, email and date of birth. When it returns false, the reason is in
// sisaScratchBuffer. An account that is being changed isn't checked
bool __cdecl checkRegisterPersonInput()
{
    if (!editingRegistration) {   // 0x101c06bc
        clearIfOnlySpaces(accountRegistration.lastName);   // 0x10292e18
        clearIfOnlySpaces(accountRegistration.firstName);   // 0x10292e18
        clearIfOnlySpaces(accountRegistration.address);   // 0x10292e18
        clearIfOnlySpaces(accountRegistration.city);   // 0x10292e18
        clearIfOnlySpaces(accountRegistration.zip);   // 0x10292e18
        clearIfOnlySpaces(accountRegistration.email);   // 0x10292e18
        wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_REG_ERROR]);   // 0x101eb590, 0x1007ff60
        if (strlen(accountRegistration.lastName) == 0 || strlen(accountRegistration.firstName) == 0) {   // 0x10292e18
            wcscat(sisaScratchBuffer, eqText.strings[SISATEXT_REG_NAME_ERROR]);   // 0x101eb590, 0x1007ff60
            return false;
        }
        if (strlen(accountRegistration.address) == 0 || strlen(accountRegistration.city) == 0 || strlen(accountRegistration.state) == 0   // 0x10292e18
            || strlen(accountRegistration.zip) == 0 || strlen(accountRegistration.country) == 0) {   // 0x10292e18
            wcscat(sisaScratchBuffer, eqText.strings[SISATEXT_REG_ADDRESS_ERROR]);   // 0x101eb590, 0x1007ff60
            return false;
        }
        if (strlen(accountRegistration.email) == 0) {   // 0x10292e18
            wcscat(sisaScratchBuffer, eqText.strings[SISATEXT_REG_EMAIL_ERROR]);   // 0x101eb590, 0x1007ff60
            return false;
        }
        if (!isDateValid(accountRegistration.birthDate)) {   // 0x10292e18
            wcscat(sisaScratchBuffer, eqText.strings[SISATEXT_REG_DOB_ERROR]);   // 0x101eb590, 0x1007ff60
            return false;
        }
        if (strcmp(accountRegistration.country, "XX") == 0) {   // 0x10292e18
            wcscat(sisaScratchBuffer, eqText.strings[SISATEXT_REG_ADDRESS_ERROR]);   // 0x101eb590, 0x1007ff60
            return false;
        }
    }
    return true;
}
