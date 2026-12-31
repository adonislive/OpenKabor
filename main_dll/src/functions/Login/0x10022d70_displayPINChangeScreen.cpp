#include "Login.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "TextStyles.h"

// 0x10022d70 -- the login screen for a new PIN, typed twice. Returns the next screen. Mistake of the DLL: after Enter it calls _wremove for its two
// copies of the PIN, which deletes a file of that name; free was meant
short __cdecl displayPINChangeScreen()
{
    bool done = false;
    bool sent = false;
    short next = SCREEN_START_MENU;
    UIButton *connectButton;
    UIButton *cancelButton;
    UIButton *helpButton;
    UIInputField *pin;
    UIInputField *again;

    surface_background(screenSurface, L"EQKlogin.bmp", 0x10);   // 0x1005e1b0
    cancelButton = button_create_standard(screenSurface, 0, 0x14a, UIPLACE_INDENT, UISTANDARD_LARGE);   // 0x1005e1b0
    connectButton = button_create_standard(screenSurface, 0, 0x118, UIPLACE_INDENT, UISTANDARD_LARGE);   // 0x1005e1b0
    button_text(connectButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CONNECTBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    button_text(cancelButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CANCELBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    helpButton = button_create_standard(screenSurface, 0, 0x17c, UIPLACE_INDENT, UISTANDARD_LARGE);   // 0x1005e1b0
    button_text(helpButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_HELPBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    pin = input_create(screenSurface, 0x127, 0x104, 0x127, 0x1a, 0x14, 0, TEXTSIZE_LARGE, TEXTCOLOR_LIGHT_BROWN, UIINPUT_CENTERED);   // 0x1005e1b0
    again = input_create(screenSurface, 0x127, 0x16d, 0x127, 0x1a, 0x11, 0, TEXTSIZE_LARGE, TEXTCOLOR_LIGHT_BROWN, UIINPUT_CENTERED);   // 0x1005e1b0
    input_make_password(again);
    input_make_password(pin);
    input_focus(pin);
    text_draw(screenSurface, 0x186, 0xf0, TEXTCOLOR_DARK_BROWN, L"New pin (8 numbers max)", TEXTSIZE_NORMAL, 0);   // 0x1005e1b0
    text_draw(screenSurface, 0x190, 0x159, TEXTCOLOR_DARK_BROWN, L"New pin again", TEXTSIZE_NORMAL, 0);   // 0x1005e1b0
    statusBackground = surface_create(0x12c, 0x14, 0x10);   // 0x1007fb24
    surface_blit(statusBackground, 0, 0, screenSurface, 0x136, 0x190, 0x12c, 0x14, 0);   // 0x1007fb24, 0x1005e1b0
    wcscpy(g_0x1022b7a0, emptyWideText);   // 0x1005e12c
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    loginScreen = SCREEN_PIN_CHANGE;   // 0x10058650
    while (!done) {
        UIEvent *event;

        switch (processLoginMessages()) {
        case SISAMSG_QUIT:
            next = SCREEN_QUIT;
            done = true;
            break;
        case SISAMSG_PIN_ANSWER:
        case SISAMSG_PIN_ANSWER2:
            next = SCREEN_START_MENU;
            done = true;
            break;
        case SISAMSG_ERROR:
        case SISA_CONNECTION_LOST:
            sent = false;
            clearStatusMessage();
            break;
        }
        event = event_get();
        if (event) {
            switch (event->type) {
            case UIEVENT_PREVIOUS_FIELD:
            case UIEVENT_NEXT_FIELD:
                if (event->element == pin)
                    input_focus(again);
                else if (event->element == again)
                    input_focus(pin);
                break;
            case UIEVENT_CLICK:
                if (event->element == pin) {
                    input_focus(again);
                } else if (event->element == helpButton) {
                    next = SCREEN_LOGIN_HELP;
                    done = true;
                } else if (event->element == cancelButton) {
                    event_post(UIEVENT_KEY, (void *)UIKEY_ESCAPE, 0, 0);
                } else if (wcslen(pin->text) > 0 && wcslen(again->text) > 0) {
                    if (event->element == again && !sent) {
                        wchar_t *pinCopy = _wcsdup(pin->text);
                        wchar_t *againCopy = _wcsdup(again->text);

                        if (submitNewPIN(pinCopy, againCopy))
                            sent = true;
                        else
                            clearStatusMessage();
                        _wremove(pinCopy);
                        _wremove(againCopy);
                    } else if (event->element == connectButton && !sent) {
                        if (submitNewPIN(pin->text, again->text))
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
    input_destroy(pin);
    input_destroy(again);
    surface_release(statusBackground);   // 0x1007fb24
    event_clear(0);
    loginScreen = -1;   // 0x10058650
    return next;
}
