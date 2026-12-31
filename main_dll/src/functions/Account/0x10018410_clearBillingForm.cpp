#include "Account.h"

// 0x10018410 -- empties accountBilling and takes away the ways to pay and the input fields for the card and the game card. The card form's rollouts and
// the control for the state stay, and take clicks where the screen no longer shows them, until 0x10017cc0 makes new ones
void __cdecl clearBillingForm()
{
    short i;

    memset(&accountBilling, 0, sizeof(accountBilling));   // 0x10293e98
    accountBilling.payment = -1;   // 0x10293e98
    accountBilling.plan = -1;   // 0x10293e98
    for (i = 0; i < 10; i++) {
        if (paymentCheckboxes[i] != 0) {   // 0x1005e760
            checkbox_destroy(paymentCheckboxes[i]);   // 0x1005e760
            paymentCheckboxes[i] = 0;   // 0x1005e760
        }
    }
    for (i = 0; i < 10; i++) {
        if (billingFields[i] != 0) {   // 0x1005e788
            input_destroy(billingFields[i]);   // 0x1005e788
            billingFields[i] = 0;   // 0x1005e788
        }
    }
    wcscpy(chosenPaymentName, emptyWideText);   // 0x1005e6bc, 0x1005e12c
    if (couponField != 0) {   // 0x1005e740
        input_destroy(couponField);   // 0x1005e740
        couponField = 0;   // 0x1005e740
    }
}
