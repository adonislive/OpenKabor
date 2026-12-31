#include "Login.h"

// 0x100224a0 -- takes one message from the server for the login screens and shows its text if it has one. Returns the message's number
short __cdecl processLoginMessages()
{
    int message;

    message = SisaLoginMsgLoop();
    switch (message) {
    case SISAMSG_ERROR:
    case SISAMSG_CHANGE_PASSWORD:
    case SISAMSG_NEXT_CODE_ANSWER:
    case SISAMSG_NEXT_CODE_ANSWER2:
    case SISAMSG_PIN_ANSWER:
    case SISAMSG_PIN_ANSWER2:
    case SISAMSG_LOGIN_TEXT:
    case SISAMSG_LOGIN_OEM:
    case SISA_CONNECTION_LOST:
        showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
        break;
    }
    return message;
}
