#include "Account.h"
#include "Login.h"

// 0x100141a0 -- the account menu: NEW ACCOUNT, CHANGE ACCOUNT, END BILLING, EXIT. The first three sign in at the registration server before they go
// on. Returns the next screen
short __cdecl displayAccountMenu()
{
    UIButton *line1;                    // the two lines of small print, made as buttons
    UIButton *line2;
    UIButton *newAccountButton;
    UIButton *changeAccountButton;
    UIButton *endBillingButton;
    UIButton *exitButton;
    UIEvent *event;
    FILE *file;
    int font;
    short next;
    bool done;
    bool sent;

    done = false;
    sent = false;
    next = SCREEN_START_MENU;
    surface_background(screenSurface, L"EQLstart.bmp", 0x10);   // 0x1005e1b0
    line1 = button_create(screenSurface, 0, 0x1bd, 0, L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp");   // 0x1005e1b0
    line2 = button_create(screenSurface, 0, 0x1cb, 0, L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp");   // 0x1005e1b0
    button_text(line1, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_OVERALY1], 0xe, 0);   // 0x1007ff60
    button_text(line2, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_OVERLAY2], 0xe, 0);   // 0x1007ff60
    newAccountButton = button_create_standard(screenSurface, 0x190, 0xd2, 0, UISTANDARD_LARGE);   // 0x1005e1b0
    changeAccountButton = button_create_standard(screenSurface, 0x190, 0xff, 0, UISTANDARD_LARGE);   // 0x1005e1b0
    endBillingButton = button_create_standard(screenSurface, 0x190, 0x12c, 0, UISTANDARD_LARGE);   // 0x1005e1b0
    exitButton = button_create_standard(screenSurface, 0x190, 0x159, 0, UISTANDARD_LARGE);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 0xd2, 0x22, eqText.strings[SISATEXT_CHANGEACCOUNTBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0xd2, 0x22, eqText.strings[SISATEXT_CANCELACCOUNTBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0xd2, 0x22, eqText.strings[SISATEXT_NEWACCOUNTBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0xd2, 0x22, eqText.strings[SISATEXT_EXITBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(changeAccountButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CHANGEACCOUNTBUTTON], font, 0);   // 0x1007ff60
    button_text(endBillingButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CANCELACCOUNTBUTTON], font, 0);   // 0x1007ff60
    button_text(newAccountButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_NEWACCOUNTBUTTON], font, 0);   // 0x1007ff60
    button_text(exitButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_EXITBUTTON], font, 0);   // 0x1007ff60
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    closeNetworkLibrary();
    while (!done) {
        switch (processLoginMessages()) {
        case SISAMSG_REGISTER:
            next = SCREEN_REGISTER_PERSON;
            done = true;
            break;
        case SISAMSG_ERROR:
        case SISA_CONNECTION_LOST:
            closeNetworkLibrary();
            SisaOpenComms(L"reg");
            sent = false;
            break;
        case SISAMSG_LOGIN_EXPIRED:
        case SISAMSG_LOGIN_EXPIRED_TEXT:
            if (screenAfterLogin == SCREEN_CHANGE_ACCOUNT || screenAfterLogin == SCREEN_CANCEL_ACCOUNT   // 0x1005877c
                || screenAfterLogin == SCREEN_ACCOUNT_HISTORY)   // 0x1005877c
                next = screenAfterLogin;   // 0x1005877c
            else
                next = SCREEN_START_MENU;
            done = true;
            break;
        case SISAMSG_LOGIN_ACCEPTED:
        case SISAMSG_OPTION_LOGIN:
        case SISAMSG_LOGIN_OEM:
            file = fopen("equname.txt", "w");
            if (file != 0) {
                fwrite(OutgoingConvert(sisa_current_handle), 0x14, 1, file);   // 0x1022b714
                fclose(file);
            }
            done = true;
            next = screenAfterLogin;   // 0x1005877c
            break;
        }
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_CLICK:
                if (event->element == newAccountButton && !sent) {
                    editingRegistration = false;   // 0x101c06bc
                    SisaOpenComms(L"reg");
                    if (attemptLogin(L"new", L"new"))
                        sent = true;
                }
                if (event->element == changeAccountButton && !sent) {   // no "else" in front: the code would come out different
                    screenAfterLogin = SCREEN_CHANGE_ACCOUNT;   // 0x1005877c
                    if (wcslen(sisa_current_handle) != 0) {   // 0x1022b714
                        closeNetworkLibrary();
                        SisaOpenComms(L"reg");
                        if (attemptLogin(sisa_current_handle, accountPassword))   // 0x1022b714, 0x1022c96c
                            sent = true;
                    } else {
                        next = SCREEN_LOGIN;
                        done = true;
                    }
                } else if (event->element == endBillingButton && !sent) {
                    screenAfterLogin = SCREEN_CANCEL_ACCOUNT;   // 0x1005877c
                    if (wcslen(sisa_current_handle) != 0) {   // 0x1022b714
                        closeNetworkLibrary();
                        SisaOpenComms(L"reg");
                        if (attemptLogin(sisa_current_handle, accountPassword))   // 0x1022b714, 0x1022c96c
                            sent = true;
                    } else {
                        next = SCREEN_LOGIN;
                        done = true;
                    }
                } else if (event->element == 0 && !sent) {   // no click has 0; left over from a button that is gone
                    wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_NOT_IMPLEMENTED]);   // 0x101eb590, 0x1007ff60
                    showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
                    next = SCREEN_ACCOUNT;
                    done = true;
                } else if (event->element == exitButton) {
                    next = SCREEN_START_MENU;
                    done = true;
                }
                break;
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    next = SCREEN_START_MENU;
                    done = true;
                }
                break;
            }
            free(event);
        }
    }
    cursorVisible = false;   // 0x1005e174
    element_destroy_all(screenSurface);   // 0x1005e1b0
    event_clear(0);
    return next;
}
