#include "Login.h"
#include "Registration.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "TextStyles.h"

// 0x100226b0 -- the login screen: name and password, and what the login server answers. For an account that has to pay it goes on to the registration
// server. Returns the next screen
short __cdecl displayLoginScreen()
{
    bool done = false;
    bool sent = false;
    short next = SCREEN_START_MENU;
    bool registering = false;
    UIButton *connectButton;
    UIButton *cancelButton;
    UIButton *helpButton;
    UIButton *overlay;                  // drawn over the picture, in the player's language; one pixel in English. Made as a button
    UIInputField *name;
    UIInputField *password;
    char lastLoginName[0x14];

    surface_background(screenSurface, L"EQKlogin.bmp", 0x10);   // 0x1005e1b0
    overlay = button_create(screenSurface, 0x10f, 0xa9, 0, getLocalizedImageName(L"EQKlogin_overlay.bmp"),   // 0x1005e1b0
        getLocalizedImageName(L"EQKlogin_overlay.bmp"), getLocalizedImageName(L"EQKlogin_overlay.bmp"));
    cancelButton = button_create_standard(screenSurface, 0, 0x14a, UIPLACE_INDENT, UISTANDARD_LARGE);   // 0x1005e1b0
    connectButton = button_create_standard(screenSurface, 0, 0x118, UIPLACE_INDENT, UISTANDARD_LARGE);   // 0x1005e1b0
    button_text(connectButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CONNECTBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    button_text(cancelButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CANCELBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    helpButton = button_create_standard(screenSurface, 0, 0x17c, UIPLACE_INDENT, UISTANDARD_LARGE);   // 0x1005e1b0
    button_text(helpButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_HELPBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    name = input_create(screenSurface, 0x127, 0x104, 0x127, 0x1a, 0x14, 0, TEXTSIZE_LARGE, TEXTCOLOR_LIGHT_BROWN, UIINPUT_CENTERED);   // 0x1005e1b0
    password = input_create(screenSurface, 0x127, 0x16d, 0x127, 0x1a, 0x11, 0, TEXTSIZE_LARGE, TEXTCOLOR_LIGHT_BROWN, UIINPUT_CENTERED);   // 0x1005e1b0
    input_make_password(password);
    input_focus(name);
    text_draw(screenSurface, 0x19a, 0xf0, TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_TAB_HANDLE], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    text_draw(screenSurface, 0x190, 0x159, TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_TAB_PASSWORD], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    statusBackground = surface_create(0x12c, 0x14, 0x10);   // 0x1007fb24
    surface_blit(statusBackground, 0, 0, screenSurface, 0x136, 0x190, 0x12c, 0x14, 0);   // 0x1007fb24, 0x1005e1b0
    if (loadLastLoginName(lastLoginName)) {
        input_insert(name, IncommingConvert(lastLoginName), true);
        input_focus(password);
    }
    premiumInfo.received = false;   // 0x10294168
    wcscpy(g_0x1022b7a0, emptyWideText);   // 0x1005e12c
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    loginScreen = SCREEN_LOGIN;   // 0x10058650
    while (!done) {
        UIEvent *event;
        FILE *file;

        switch (processLoginMessages()) {
        case SISAMSG_QUIT:
            next = SCREEN_QUIT;
            done = true;
            break;
        case SISAMSG_REGISTER:
            if (!registering) {
                next = SCREEN_REGISTER_PERSON;
                done = true;
            } else {
                showStatusMessage(eqText.strings[CONNECT_REGISTRATION]);   // 0x1007ff60
                screenAfterLogin = next == SCREEN_BILLING_LEGENDS ? SCREEN_BILLING_LEGENDS : SCREEN_EDIT_BILLING;   // 0x1005877c
                closeNetworkLibrary();
                SisaOpenComms(L"reg");
                showStatusMessage(eqText.strings[PREP_REG]);   // 0x1007ff60
                attemptLogin(sisa_current_handle, accountPassword);   // 0x1022b714, 0x1022c96c
            }
            break;
        case SISAMSG_NEXT_CODE:
            done = true;
            next = SCREEN_NEXT_CODE;
            break;
        case SISAMSG_CHANGE_PIN:
            done = true;
            next = SCREEN_PIN_CHANGE;
            break;
        case SISAMSG_LOGIN_EXPIRED:
        case SISAMSG_LOGIN_EXPIRED_TEXT:
            clearStatusMessage();
            if (showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_NOWBUTTON],   // 0x1005e1b0, 0x101eb590, 0x1007ff60
                    eqText.strings[SISATEXT_LATERBUTTON])) {   // 0x1007ff60
                requestPlans();
                registering = true;
            } else if (screenAfterLogin == SCREEN_CHANGE_ACCOUNT || screenAfterLogin == SCREEN_CANCEL_ACCOUNT   // 0x1005877c
                || screenAfterLogin == SCREEN_ACCOUNT_HISTORY) {   // 0x1005877c
                next = screenAfterLogin;   // 0x1005877c
                done = true;
            } else {
                next = SCREEN_START_MENU;
                done = true;
            }
            break;
        case SISAMSG_TRANSFER:
            screenAfterLogin = SCREEN_CHARACTER_TRANSFER;   // 0x1005877c  fall through
        case SISAMSG_LOGIN_ACCEPTED:
        case SISAMSG_OPTION_LOGIN:
        case SISAMSG_LOGIN_OEM:
            file = fopen("equname.txt", "w");
            if (file) {
                fwrite(OutgoingConvert(sisa_current_handle), 0x14, 1, file);   // 0x1022b714
                fclose(file);
            }
            if (registering || screenAfterLogin == SCREEN_CHANGE_ACCOUNT || screenAfterLogin == SCREEN_CANCEL_ACCOUNT   // 0x1005877c
                || screenAfterLogin == SCREEN_ACCOUNT_HISTORY) {   // 0x1005877c
                done = true;
                next = screenAfterLogin;   // 0x1005877c
            } else {
                sendNetworkCommand(SISAMSG_REQUEST_PREMIUM_INFO);
            }
            break;
        case SISAMSG_ERROR:
        case SISA_CONNECTION_LOST:
            sent = false;   // fall through
        case SISAMSG_LOGIN_TEXT:
            clearStatusMessage();
            break;
        case SISAMSG_REQUEST_PREMIUM_INFO:
            if (premiumInfo.status == PREMIUMSTATUS_INVITED && premiumInfo.daysLeft && askToBuyLegends()) {   // 0x10294168
                requestPlans();
                registering = true;
                next = SCREEN_BILLING_LEGENDS;
            } else {
                freeRegStrings();
                done = true;
                next = screenAfterLogin;   // 0x1005877c
            }
            break;
        }
        event = event_get();
        if (event) {
            switch (event->type) {
            case UIEVENT_PREVIOUS_FIELD:
            case UIEVENT_NEXT_FIELD:
                if (event->element == name)
                    input_focus(password);
                else if (event->element == password)
                    input_focus(name);
                break;
            case UIEVENT_CLICK:
                if (event->element == name) {
                    input_focus(password);
                } else if (event->element == helpButton) {
                    next = SCREEN_LOGIN_HELP;
                    done = true;
                } else if (event->element == cancelButton) {
                    event_post(UIEVENT_KEY, (void *)UIKEY_ESCAPE, 0, 0);
                } else if (wcslen(name->text) > 0 && wcslen(password->text) > 0) {
                    if ((event->element == connectButton || event->element == password) && !sent) {
                        closeNetworkLibrary();
                        SisaOpenComms(L"login");
                        if (attemptLogin(name->text, password->text))
                            sent = true;
                        else
                            clearStatusMessage();
                    }
                }
                break;
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    focusedField = 0;   // 0x1005e1bc
                    done = true;
                }
                break;
            }
            free(event);
        }
    }
    focusedField = 0;   // 0x1005e1bc
    cursorVisible = false;   // 0x1005e174
    button_destroy(connectButton);
    button_destroy(cancelButton);
    button_destroy(helpButton);
    button_destroy(overlay);
    input_destroy(name);
    input_destroy(password);
    surface_release(statusBackground);   // 0x1007fb24
    event_clear(0);
    loginScreen = -1;   // 0x10058650
    return next;
}
