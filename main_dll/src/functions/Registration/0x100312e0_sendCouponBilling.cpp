#include <string.h>
#include "Account.h"

// 0x100312e0 -- sends the billing form as 0x10031280 does, to pay with the game card. Mistake of the DLL: the same as in 0x10031280
bool __cdecl sendCouponBilling()
{
    char plain[0x2d0];       // the size of accountBilling, up to a multiple of 8
    char encrypted[0x2d0];

    memcpy(plain, &accountBilling, sizeof(accountBilling));   // 0x10293e98
    encryptData(plain, encrypted, sizeof(plain));
    pack_begin(SISAMSG_SEND_COUPON_BILLING);
    pack_bytes(encrypted, sizeof(encrypted));
    sendPackedMessage();
    return true;
}
