#include "Login.h"
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "TextStyles.h"

// 0x10023190 -- the login screen for the next code. Returns the next screen. Mistake of the DLL: after Enter its copy of the code isn't freed
short __cdecl displayNextCodeScreen()
{
    bool done = false;
    bool sent = false;
    short next = SCREEN_START_MENU;
    UIButton *connectButton;
    UIButton *cancelButton;
    UIButton *helpButton;
    UIInputField *code;

    surface_background(screenSurface, L"EQKlogin.bmp", 0x10);   // 0x1005e1b0
    cancelButton = button_create_standard(screenSurface, 0, 0x14a, UIPLACE_INDENT, UISTANDARD_LARGE);   // 0x1005e1b0
    connectButton = button_create_standard(screenSurface, 0, 0x118, UIPLACE_INDENT, UISTANDARD_LARGE);   // 0x1005e1b0
    button_text(connectButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CONNECTBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    button_text(cancelButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CANCELBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    helpButton = button_create_standard(screenSurface, 0, 0x17c, UIPLACE_INDENT, UISTANDARD_LARGE);   // 0x1005e1b0
    button_text(helpButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_HELPBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    code = input_create(screenSurface, 0x127, 0x16d, 0x127, 0x1a, 0x11, 0, TEXTSIZE_LARGE, TEXTCOLOR_LIGHT_BROWN, UIINPUT_CENTERED);   // 0x1005e1b0
    input_make_password(code);
    text_draw(screenSurface, 0x19a, 0xf0, TEXTCOLOR_DARK_BROWN, emptyWideText, TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1005e12c
    text_draw(screenSurface, 0x190, 0x159, TEXTCOLOR_DARK_BROWN, L"Next Code", TEXTSIZE_NORMAL, 0);   // 0x1005e1b0
    statusBackground = surface_create(0x12c, 0x14, 0x10);   // 0x1007fb24
    surface_blit(statusBackground, 0, 0, screenSurface, 0x136, 0x190, 0x12c, 0x14, 0);   // 0x1007fb24, 0x1005e1b0
    wcscpy(g_0x1022b7a0, emptyWideText);   // 0x1005e12c
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    loginScreen = SCREEN_NEXT_CODE;   // 0x10058650
    while (!done) {
        UIEvent *event;

        switch (processLoginMessages()) {
        case SISAMSG_QUIT:
            next = SCREEN_QUIT;
            done = true;
            break;
        case SISAMSG_NEXT_CODE_ANSWER:
        case SISAMSG_NEXT_CODE_ANSWER2:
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
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    focusedField = 0;   // 0x1005e1bc
                    done = true;
                }
                break;
            case UIEVENT_CLICK:
                if (event->element == helpButton) {
                    next = SCREEN_LOGIN_HELP;
                    done = true;
                } else if (event->element == cancelButton) {
                    event_post(UIEVENT_KEY, (void *)UIKEY_ESCAPE, 0, 0);
                } else if (wcslen(code->text) > 0) {
                    if (event->element == code && !sent) {
                        if (submitNextCode(_wcsdup(code->text)))
                            sent = true;
                        else
                            clearStatusMessage();
                    } else if (event->element == connectButton && !sent) {
                        if (submitNextCode(code->text))
                            sent = true;
                        else
                            clearStatusMessage();
                    }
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
    input_destroy(code);
    surface_release(statusBackground);   // 0x1007fb24
    event_clear(0);
    loginScreen = -1;   // 0x10058650
    return next;
}
