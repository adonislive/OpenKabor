#include "Registration.h"

// 0x10031340 -- asks the server about the game card with this number; its answer is SISAMSG_COUPON_VALUE
void __cdecl requestCouponValue(const char *coupon)
{
    pack_begin(SISAMSG_COUPON);
    pack_string(coupon);
    sendPackedMessage();
}
