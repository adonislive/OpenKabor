#include "Account.h"
#include "ServerList.h"

// 0x10019990 -- the menu CHANGE ACCOUNT: EDIT REGISTRATION, EDIT BILLING, CHANGE PASSWORD, EXIT. Returns the next screen. The branch for element 0
// belongs to a button for the expansions, which is no longer there. Mistake of the DLL: with accountState -1 it returns next without ever setting it
short __cdecl displayChangeAccountMenu()
{
    UIButton *line1;                    // the two lines of small print, made as buttons
    UIButton *line2;
    UIButton *registrationButton;
    UIButton *billingButton;
    UIButton *passwordButton;
    UIButton *exitButton;
    UIEvent *event;
    int font;
    short message;
    short next;
    bool done;
    bool sent;
    wchar_t password[0x12];

    done = false;
    sent = false;
    surface_background(screenSurface, L"EQLstart.bmp", 0x10);   // 0x1005e1b0
    line1 = button_create(screenSurface, 0, 0x1bd, 0, L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp");   // 0x1005e1b0
    line2 = button_create(screenSurface, 0, 0x1cb, 0, L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp");   // 0x1005e1b0
    button_text(line1, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_OVERALY1], 0xe, 0);   // 0x1007ff60
    button_text(line2, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_OVERLAY2], 0xe, 0);   // 0x1007ff60
    registrationButton = button_create_standard(screenSurface, 0x190, 0xd2, 0, UISTANDARD_LARGE);   // 0x1005e1b0
    billingButton = button_create_standard(screenSurface, 0x190, 0xff, 0, UISTANDARD_LARGE);   // 0x1005e1b0
    passwordButton = button_create_standard(screenSurface, 0x190, 0x12c, 0, UISTANDARD_LARGE);   // 0x1005e1b0
    exitButton = button_create_standard(screenSurface, 0x190, 0x159, 0, UISTANDARD_LARGE);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 0xd2, 0x22, eqText.strings[SISATEXT_CHANGEPASSWORDBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0xd2, 0x22, eqText.strings[SISATEXT_CHANGESUBBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0xd2, 0x22, eqText.strings[SISATEXT_CHANGEREGBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0xd2, 0x22, eqText.strings[SISATEXT_EXITBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(passwordButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CHANGEPASSWORDBUTTON], font, 0);   // 0x1007ff60
    button_text(billingButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CHANGESUBBUTTON], font, 0);   // 0x1007ff60
    button_text(registrationButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CHANGEREGBUTTON], font, 0);   // 0x1007ff60
    button_text(exitButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_EXITBUTTON], font, 0);   // 0x1007ff60
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    if (accountState == -1)   // 0x1005e294
        done = true;
    while (!done) {
        message = processLoginMessages();
        if (message != 0)
            sent = false;
        switch (message) {
        case SISAMSG_CHANGE_PASSWORD:
            wcscpy(accountPassword, password);   // 0x1022c96c
            break;
        case SISAMSG_REPORT_REGISTER:
            done = true;
            next = SCREEN_REGISTER_PERSON;
            editingRegistration = true;   // 0x101c06bc
            break;
        case SISAMSG_REGISTER:
            if (next == SCREEN_EDIT_BILLING)
                done = true;
            else if (next == SCREEN_REGISTER_PERSON)
                requestRegistrationReport();
            break;
        }
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_CLICK:
                if (event->element == registrationButton && !sent) {
                    sent = true;
                    requestPlans();
                    next = SCREEN_REGISTER_PERSON;
                } else if (event->element == billingButton && !sent) {
                    sent = true;
                    requestPlans();
                    next = SCREEN_EDIT_BILLING;
                } else if (event->element == passwordButton && !sent) {
                    if (showChangePasswordDialog(password))
                        sendPasswordChangeToServer(accountPassword, password);   // 0x1022c96c
                } else if (event->element == 0 && !sent) {
                    next = SCREEN_EXPANSIONS;
                    returnScreen = SCREEN_CHANGE_ACCOUNT;   // 0x1005877e
                    done = true;
                } else if (event->element == exitButton) {
                    next = SCREEN_ACCOUNT;
                    done = true;
                }
                break;
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    next = SCREEN_ACCOUNT;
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
