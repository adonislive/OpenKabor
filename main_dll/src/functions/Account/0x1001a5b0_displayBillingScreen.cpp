#include "Account.h"

// 0x1001a5b0 -- shows the billing screen with this number, if the account's state allows it, else the server's text about the state. Returns the next
// screen
int __cdecl displayBillingScreen(int screen)
{
    switch (accountState) {   // 0x1005e294
    case ACCOUNTSTATE_SUBSCRIBED:
    case 2:   // nothing in the DLL says what 2 and 3 mean
    case 3:
    case ACCOUNTSTATE_NO_FREE_MONTH:
        if (screen == SCREEN_BILLING_EQ)
            return displayBillingFormScreen(accountState, 0);   // 0x1005e294
        if (screen == SCREEN_BILLING_LEGENDS)
            return displayBillingFormScreen(accountState, 1);   // 0x1005e294
        return displayBillingChoiceScreen(accountState);   // 0x1005e294
    }
    if (wcslen(accountStateText) != 0) {   // 0x1005e2bc
        cursorVisible = true;   // 0x1005e174
        showConfirmationDialog(screenSurface, accountStateText, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x1005e2bc, 0x1007ff60
        cursorVisible = false;   // 0x1005e174
    }
    return SCREEN_ACCOUNT;
}
