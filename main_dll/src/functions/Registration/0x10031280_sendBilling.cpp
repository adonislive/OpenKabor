#include <string.h>
#include "Account.h"

// 0x10031280 -- sends the billing form, encrypted. Always returns true. Mistake of the DLL: the last 4 of the bytes it encrypts are never set
bool __cdecl sendBilling()
{
    char plain[0x2d0];       // the size of accountBilling, up to a multiple of 8
    char encrypted[0x2d0];

    memcpy(plain, &accountBilling, sizeof(accountBilling));   // 0x10293e98
    encryptData(plain, encrypted, sizeof(plain));
    pack_begin(SISAMSG_SEND_BILLING);
    pack_bytes(encrypted, sizeof(encrypted));
    sendPackedMessage();
    return true;
}
