#include "Account.h"

// 0x10018100 -- shows the input field for a game card's number, after the last plan was chosen
void __cdecl createCouponField()
{
    labelNumber = REGTEXT_COUPON;   // 0x1005e7c8
    createFormInputField(0xb8, 0x94, regStrings->getEntry(labelNumber)->getName(), &couponField, 0x40, 0);   // 0x102955a8, 0x1005e7c8, 0x1005e740
    labelNumber++;   // 0x1005e7c8
    input_focus(couponField);   // 0x1005e740
}
