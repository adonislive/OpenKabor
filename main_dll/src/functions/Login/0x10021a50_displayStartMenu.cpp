#include "Login.h"
#include <stdlib.h>
#include <wchar.h>
#include "TextStyles.h"

// 0x10021a50 -- the start menu: CONNECT, ACCOUNT, CREDITS, OPTIONS, EXIT, and two lines of small print. Closes the connection. Returns the next
// screen
short __cdecl displayStartMenu()
{
    bool done = false;
    short next;
    UIButton *line1;                    // the two lines of small print, made as buttons
    UIButton *line2;
    UIButton *connectButton;
    UIButton *accountButton;
    UIButton *creditsButton;
    UIButton *optionsButton;
    UIButton *exitButton;
    int font;

    surface_background(screenSurface, L"EQLstart.bmp", 0x10);   // 0x1005e1b0
    line1 = button_create(screenSurface, 0, 0x1bd, 0, L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp");   // 0x1005e1b0
    line2 = button_create(screenSurface, 0, 0x1cb, 0, L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp", L"EQLstart_overlay.bmp");   // 0x1005e1b0
    button_text(line1, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_OVERALY1], 0xe, 0);   // 0x1007ff60
    button_text(line2, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_OVERLAY2], 0xe, 0);   // 0x1007ff60
    connectButton = button_create_standard(screenSurface, 0x190, 0xd2, 0, UISTANDARD_LARGE);   // 0x1005e1b0
    accountButton = button_create_standard(screenSurface, 0x190, 0xff, 0, UISTANDARD_LARGE);   // 0x1005e1b0
    creditsButton = button_create_standard(screenSurface, 0x190, 0x12c, 0, UISTANDARD_LARGE);   // 0x1005e1b0
    optionsButton = button_create_standard(screenSurface, 0x190, 0x159, 0, UISTANDARD_LARGE);   // 0x1005e1b0
    exitButton = button_create_standard(screenSurface, 0x190, 0x186, 0, UISTANDARD_LARGE);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 0xd2, 0x22, eqText.strings[SISATEXT_CONNECTBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0xd2, 0x22, eqText.strings[SISATEXT_ACCOUNTBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0xd2, 0x22, eqText.strings[SISATEXT_CREDITSBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0xd2, 0x22, eqText.strings[SISATEXT_CONFIGBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0xd2, 0x22, eqText.strings[SISATEXT_EXITBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(connectButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CONNECTBUTTON], font, 0);   // 0x1007ff60
    button_text(accountButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_ACCOUNTBUTTON], font, 0);   // 0x1007ff60
    button_text(creditsButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CREDITSBUTTON], font, 0);   // 0x1007ff60
    button_text(optionsButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CONFIGBUTTON], font, 0);   // 0x1007ff60
    button_text(exitButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_EXITBUTTON], font, 0);   // 0x1007ff60
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    closeNetworkLibrary();
    while (!done) {
        UIEvent *event = event_get();
        if (event) {
            switch (event->type) {
            case UIEVENT_KEY:
                switch (event->key) {
                case UIKEY_ESCAPE:
                    gfx_update();
                    next = SCREEN_QUIT;
                    done = true;
                    break;
                case UIKEY_ENTER:
                    next = SCREEN_LOGIN;
                    screenAfterLogin = SCREEN_NEWS_CHECK;   // 0x1005877c
                    showDriverWarningDialog();
                    done = true;
                    break;
                }
                break;
            case UIEVENT_CLICK:
                if (event->element == connectButton) {
                    showDriverWarningDialog();
                    next = SCREEN_LOGIN;
                    screenAfterLogin = SCREEN_NEWS_CHECK;   // 0x1005877c
                    done = true;
                } else if (event->element == accountButton) {
                    next = SCREEN_ACCOUNT;
                    done = true;
                } else if (event->element == optionsButton) {
                    next = SCREEN_OPTIONS;
                    done = true;
                } else if (event->element == creditsButton) {
                    next = SCREEN_CREDITS;
                    done = true;
                } else if (event->element == exitButton) {
                    wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_QUIT_PROMPT]);   // 0x101eb590, 0x1007ff60
                    if (showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_YESBUTTON],   // 0x1005e1b0, 0x101eb590, 0x1007ff60
                            eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                        event_post(UIEVENT_KEY, (void *)UIKEY_ESCAPE, 0, 0);
                }
                break;
            }
            free(event);
        }
    }
    cursorVisible = false;   // 0x1005e174
    button_destroy(connectButton);
    button_destroy(accountButton);
    button_destroy(optionsButton);
    button_destroy(creditsButton);
    button_destroy(exitButton);
    button_destroy(line1);
    button_destroy(line2);
    event_clear(0);
    return next;
}
