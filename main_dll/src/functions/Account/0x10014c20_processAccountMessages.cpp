#include "Account.h"

// 0x10014c20 -- takes the server's messages on the account screens, shows the text that some of them bring, and closes the dialog that says to wait.
// Returns the number of the last message, SISA_CONNECTION_LOST when the connection is lost, 0 when there was none or when it has no case here; with 0
// the dialog stays open
int __cdecl processAccountMessages()
{
    int message;

    message = processRegistrationMessages();
    switch (message) {
    case 0:
        return 0;
    case SISAMSG_ERROR:
    case SISAMSG_REGISTRATION_REFUSED:
    case SISAMSG_BILLING_REFUSED:
    case SISAMSG_COUPON_REFUSED:
    case SISAMSG_REGISTRATION_DONE_TEXT:
        showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
        break;
    case SISAMSG_REGISTRATION_DONE:
    case SISAMSG_BILLING_DONE:
    case SISAMSG_COUPON_VALUE:
    case SISAMSG_HISTORY:
    case SISAMSG_REQUEST_PREMIUM_INFO:
    case SISAMSG_PREMIUM_DISCOUNT:
        break;
    case SISA_CONNECTION_LOST:
        showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_REGTIMEOUT], eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x1007ff60
        break;
    default:
        return 0;
    }
    if (message != 0 && waitDialogOpen) {   // message is never 0 here; the DLL tests it all the same. 0x1005e7b4
        waitDialogOpen = false;   // 0x1005e7b4
        closeWaitDialog();
    }
    return message;
}
