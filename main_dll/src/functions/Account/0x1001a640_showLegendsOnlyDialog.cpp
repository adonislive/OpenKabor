#include "Account.h"

// 0x1001a640 -- says that a server is for Legends only and asks whether to subscribe. Returns SCREEN_BILLING_LEGENDS for yes, SCREEN_QUIT when the web
// page about it was opened, 0 for no or when that page couldn't be opened (here 0 isn't SCREEN_LOGIN)
int __cdecl showLegendsOnlyDialog()
{
    UISurface *image;
    UITextBox *box;
    UIButton *yesButton;
    UIButton *webButton;
    UIButton *noButton;
    UIEvent *event;
    wchar_t webText[0x20];
    wchar_t yesText[0x20];
    wchar_t noText[0x20];
    int font;
    int next;
    bool done;

    dialog_push();
    surface_darken(screenSurface);   // 0x1005e1b0
    done = false;
    next = SCREEN_QUIT;
    image = surface_load_cached(L"dialogmedium.bmp", 0x10);
    surface_blit(screenSurface, 0x55, 0x32, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);   // 0x1005e1b0
    surface_release(image);
    box = textbox_create(screenSurface, 0x87, 0x64, 0x172, 0xc8, 0x14, TEXTCOLOR_DARK_BROWN, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
    yesButton = button_create_standard(screenSurface, 0x55, 0x1a9, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_SMALL);   // 0x1005e1b0
    wcscpy(yesText, eqText.strings[SISATEXT_YESBUTTON]);   // 0x1007ff60
    font = text_fit_font(screenSurface, 0x50, 0x22, yesText, 0x19, 0);   // 0x1005e1b0
    webButton = button_create_standard(screenSurface, 0x55, 0x1a9, UIPLACE_BOTTOM | UIPLACE_CENTER_X, UISTANDARD_SMALL);   // 0x1005e1b0
    wcscpy(webText, eqText.strings[LAUNCH_WWW]);   // 0x1007ff60
    font = text_fit_font(screenSurface, 0x50, 0x22, webText, font, 0);   // 0x1005e1b0
    noButton = button_create_standard(screenSurface, 0x22b, 0x1a9, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_SMALL);   // 0x1005e1b0
    wcscpy(noText, eqText.strings[SISATEXT_NOBUTTON]);   // 0x1007ff60
    font = text_fit_font(screenSurface, 0x50, 0x22, noText, font, 0);   // 0x1005e1b0
    button_text(yesButton, TEXTCOLOR_BLACK, yesText, font, 0);
    button_text(webButton, TEXTCOLOR_BLACK, webText, font, 0);
    button_text(noButton, TEXTCOLOR_BLACK, noText, font, 0);
    wcsncpy(sisaScratchBuffer, eqText.strings[ABOUT_PREMIUM_INFO], 0x20000);   // 0x101eb590, 0x1007ff60
    sisaScratchBuffer[0x1ffff] = 0;   // 0x101eb590
    textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
    while (!done) {
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_KEY:
                switch (event->key) {
                case UIKEY_ENTER:
                    done = true;
                    next = SCREEN_BILLING_LEGENDS;
                    break;
                case UIKEY_ESCAPE:
                    done = true;
                    next = 0;
                    break;
                }
                break;
            case UIEVENT_CLICK:
                if (event->element == yesButton) {
                    done = true;
                    next = SCREEN_BILLING_LEGENDS;
                } else if (event->element == webButton) {
                    done = true;
                    if (launchBrowserWithURL(eqText.strings[ABOUT_PREMIUM_WEBPAGE])) {   // 0x1007ff60
                        showConfirmationDialog(screenSurface, eqText.strings[ABOUT_PREMIUM_WEBPAGE_LAUNCHED],   // 0x1005e1b0, 0x1007ff60
                            eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                        next = SCREEN_QUIT;
                    } else {
                        _snwprintf(sisaScratchBuffer, 0x20000, eqText.strings[LAUNCH_WWW_FAILED],   // 0x101eb590, 0x1007ff60
                            eqText.strings[ABOUT_PREMIUM_WEBPAGE]);   // 0x1007ff60
                        sisaScratchBuffer[0x1ffff] = 0;   // 0x101eb590
                        showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
                        next = 0;
                    }
                } else if (event->element == noButton) {
                    done = true;
                    next = 0;
                }
                break;
            }
            free(event);
        }
    }
    textbox_destroy(box);
    button_destroy(yesButton);
    button_destroy(webButton);
    if (noButton != 0)
        button_destroy(noButton);
    dialog_pop();
    return next;
}
