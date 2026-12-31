#include "Account.h"

// 0x10017be0 -- shows the ways to pay, after a plan was chosen
void __cdecl createPaymentCheckboxes()
{
    int checked;

    labelNumber = REGTEXT_PAYMENT;   // 0x1005e7c8
    paymentCount = regStrings->getEntry(labelNumber)->size;   // 0x1005e250, 0x102955a8, 0x1005e7c8
    if (accountBilling.payment != -1)   // 0x10293e98
        checked = 1 << accountBilling.payment;   // 0x10293e98
    else
        checked = 0;
    text_draw(screenSurface, 0x37, 0xad, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                      regStrings->getEntry(labelNumber)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8, 0x1005e7c8
    createCheckboxGroup(paymentCheckboxes, 0xb8, 0xad, regStrings->getEntry(labelNumber), 0xc8, 0x12, checked);   // 0x1005e760, 0x102955a8, 0x1005e7c8
    chosenPaymentCheckbox = 0;   // 0x1005e7b0
    if (accountBilling.payment != -1)   // 0x10293e98
        chosenPaymentCheckbox = paymentCheckboxes[accountBilling.payment];   // 0x1005e7b0, 0x1005e760, 0x10293e98
    labelNumber++;   // 0x1005e7c8
}
