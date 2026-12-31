#include <stdlib.h>
#include <string.h>
#include "UI.h"
#include "TextStyles.h"

// 0x10004a20 -- the dialog with the twelve macros. What follows #macro in the chat is in arguments: a number opens that macro first,
// and this dialog only after BACK or Escape there; with "quick" or "q" its text comes at once. The text to send goes into textToSend
void __cdecl showMacroListDialog(wchar_t *textToSend, wchar_t *arguments)
{
    UIButton *buttons[12];
    char macro[0x10];
    char name[0x20];
    char number[0x10];
    wchar_t *token;
    UISurface *image;
    UITextBox *box;
    UIButton *back;
    UIEvent *event;
    int wanted, flags, row, column, i, x, y, left, top;
    bool done;

    if (arguments != 0) {
        token = wcstok(arguments, L" ");
        if (token != 0) {
            wanted = _wtol(token);
            itoa(wanted, macro, 10);
            if (wanted > 0 && wanted <= 12) {
                flags = 0;
                for (token = wcstok(0, L" "); token != 0; token = wcstok(0, L" ")) {
                    if (wcsnicmp(token, L"quick", 5) == 0 || wcsnicmp(token, L"q", 1) == 0)
                        flags |= MACROFLAG_QUICK;
                }
                if (showMacroDialog(macro, textToSend, flags) == 0)
                    return;
            }
        }
    }
    dialog_push();
    done = false;
    image = surface_load_cached(L"dialogmedium.bmp", 0x10);
    surface_blit(screenSurface, 0x55, 0x35, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);   // 0x1005e1b0
    surface_release(image);
    box = textbox_create(screenSurface, 0x82, 0x67, 0x17c, 0x46, 5, TEXTCOLOR_DARK_BROWN, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
    textbox_printf(box, L"Chat giving you tired hands and sore fingers? We're here to help! "
                        L"Please press a macro button below to bring up an edit/save/send macro screen. "
                        L"<EMPTY> macro slots are also provided for your convenience. Macros 1 to %d are reserved; you can edit the rest.", 5);
    back = button_create_standard(screenSurface, 0x114, 0x1ac, UIPLACE_BOTTOM | UIPLACE_CENTER_X, UISTANDARD_SMALL);   // 0x1005e1b0
    button_text(back, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_EXITBUTTON], 0xe, 0);   // 0x1007ff60
    i = 0;
    y = 0;
    for (row = 0; row < 4; row++) {
        x = 0;
        for (column = 0; column < 3; column++) {
            buttons[i] = button_create_standard(screenSurface, x + 0xa8, y + 0xa8, 0, UISTANDARD_SMALL);   // 0x1005e1b0
            itoa(i + 1, number, 10);
            getMacroName(number, name);
            button_text(buttons[i], TEXTCOLOR_BLACK, IncommingConvert(name), 0xc, 0);
            text_draw(screenSurface, x + 0x9d, y + 0xa8, TEXTCOLOR_BLACK, IncommingConvert(number), 0xc, 0);   // 0x1005e1b0
            i++;
            x += 0x6c;
        }
        y += 0x2c;
    }
    while (!done) {
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_CLICK:
                if (event->element == back)
                    done = true;
                else {
                    for (i = 0; i < 12; i++) {
                        if (event->element == buttons[i]) {
                            itoa(i + 1, number, 10);
                            if (showMacroDialog(number, textToSend, 0) == 0)
                                done = true;
                            else {
                                getMacroName(number, name);
                                left = buttons[i]->area.left;
                                top = buttons[i]->area.top;
                                button_destroy(buttons[i]);
                                buttons[i] = button_create_standard(screenSurface, left, top, 0, UISTANDARD_SMALL);   // 0x1005e1b0
                                button_text(buttons[i], TEXTCOLOR_BLACK, IncommingConvert(name), 0xc, 0);
                            }
                            break;
                        }
                    }
                }
                break;
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE)
                    done = true;
                break;
            }
            free(event);
        }
    }
    textbox_destroy(box);
    for (i = 0; i < 12; i++)
        button_destroy(buttons[i]);
    button_destroy(back);
    dialog_pop();
}
