#include <string.h>
#include "ConfigFile.h"
#include "Account.h"

// 0x100311b0 -- sends the registration, encrypted. Always returns true
bool __cdecl sendRegistration()
{
    char plain[sizeof(AccountRegistration)];
    char encrypted[sizeof(AccountRegistration)];

    trimAndEncodeSpaces(accountRegistration.firstName);   // 0x10292e18
    trimAndEncodeSpaces(accountRegistration.lastName);   // 0x10292e18
    trimAndEncodeSpaces(accountRegistration.middleInitial);   // 0x10292e18
    trimAndEncodeSpaces(accountRegistration.address);   // 0x10292e18
    trimAndEncodeSpaces(accountRegistration.city);   // 0x10292e18
    trimAndEncodeSpaces(accountRegistration.workOrSchool);   // 0x10292e18
    trimAndEncodeSpaces(accountRegistration.heardWhere);   // 0x10292e18
    trimAndEncodeSpaces(accountRegistration.provider);   // 0x10292e18
    trimAndEncodeSpaces(accountRegistration.videoCard);   // 0x10292e18
    memcpy(plain, &accountRegistration, sizeof(plain));   // 0x10292e18
    encryptData(plain, encrypted, sizeof(plain));
    pack_begin(SISAMSG_SEND_REGISTRATION);
    pack_bytes(encrypted, sizeof(encrypted));
    pack_long(getConfigFileReader(true, "eqfecfg.cfg")->language);
    sendPackedMessage();
    return true;
}
