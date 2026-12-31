#include "Account.h"

// 0x10019ce0 -- END BILLING: asks for the password and tells the server to end the billing. When it was a Legends account, it offers to open the web
// page on moving the characters back to the normal servers. Mistake of the DLL: that is the dialog's second button, so Escape opens the page too. Returns
// the next screen
short __cdecl displayEndBillingScreen()
{
    UIButton *line1;                    // the two lines of small print, made as buttons
    UIButton *line2;
    UIEvent *event;
    int message;
    int next;
    bool done;

    done = false;
    surface_background(screenSurface, L"EQLstart.bmp", 0x10);   // 0x1005e1b0
    line1 = button_create(screenSurface, 0, 0x1bd, 0, L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp");   // 0x1005e1b0
    line2 = button_create(screenSurface, 0, 0x1cb, 0, L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp");   // 0x1005e1b0
    button_text(line1, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_OVERALY1], 0xe, 0);   // 0x1007ff60
    button_text(line2, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_OVERLAY2], 0xe, 0);   // 0x1007ff60
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    next = SCREEN_ACCOUNT;
    if (accountState == -1)   // 0x1005e294
        done = true;
    else if (accountState == ACCOUNTSTATE_SUBSCRIBED) {   // 0x1005e294
        if (showEndBillingDialog())
            sendEndBilling();
        else
            done = true;
    } else {
        showConfirmationDialog(screenSurface, accountStateText, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x1005e2bc, 0x1007ff60
        done = true;
    }
    while (!done) {
        message = processRegistrationMessages();
        if (message != 0 && waitDialogOpen) {   // 0x1005e7b4
            waitDialogOpen = false;   // 0x1005e7b4
            closeWaitDialog();
        }
        switch (message) {
        case SISAMSG_PREMIUM_CANCELLED:
            done = true;
            if (!showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_CANCELLED_PREMIUM_ACCOUNT],   // 0x1005e1b0, 0x1007ff60
                    eqText.strings[SISATEXT_OKBUTTON], eqText.strings[LAUNCH_WWW])) {   // 0x1007ff60
                if (launchBrowserWithURL(eqText.strings[CANCELLED_PREMIUM_WEBPAGE])) {   // 0x1007ff60
                    showConfirmationDialog(screenSurface, eqText.strings[CANCELLED_PREMIUM_WEBPAGE_LAUNCHED],   // 0x1005e1b0, 0x1007ff60
                        eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                    next = SCREEN_QUIT;
                } else {
                    _snwprintf(sisaScratchBuffer, 0x20000, eqText.strings[LAUNCH_WWW_FAILED],   // 0x101eb590, 0x1007ff60
                        eqText.strings[CANCELLED_PREMIUM_WEBPAGE]);   // 0x1007ff60
                    sisaScratchBuffer[0x1ffff] = 0;   // 0x101eb590
                    showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
                }
            }
            break;
        case SISA_CONNECTION_LOST:
            wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_LOSTCON]);   // 0x101eb590, 0x1007ff60
        case SISAMSG_ERROR:
        case SISAMSG_END_BILLING:
            if (message == SISAMSG_ERROR && wcslen(sisaScratchBuffer) == 0) {   // 0x101eb590
                wcsncpy(sisaScratchBuffer, eqText.strings[SISATEXT_BILLING_TIMEOUT], 0x20000);   // 0x101eb590, 0x1007ff60
                sisaScratchBuffer[0x1ffff] = 0;   // 0x101eb590
            }
            done = true;
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            break;
        }
        event = event_get();
        if (event != 0) {
            if (event->type == UIEVENT_KEY && event->key == UIKEY_ESCAPE) {
                gfx_update();
                done = true;
            }
            free(event);
        }
    }
    cursorVisible = false;   // 0x1005e174
    button_destroy(line1);
    button_destroy(line2);
    event_clear(0);
    return next;
}
