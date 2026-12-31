#include <stdlib.h>
#include <wchar.h>
#include "UI.h"
#include "TextStyles.h"

// 0x10002390 -- shows the server's vote. buttons: 1 for No and Yes, 2 for A and B, 3 for A, B and C. Returns the answer's number from 0 in this order, -1
// after Escape, -2 when there is no text or buttons has another value.
// Mistake of the DLL: a text of 0x800 characters or more runs over the array copy; voteText has room for 0xbb8
int __cdecl showVoteDialog(UISurface *surface, const wchar_t *text, int buttons)
{
    wchar_t copy[0x800];
    UIButton *button[4];
    UISurface *image;
    UITextBox *box;
    UIEvent *event;
    int result, font, i;
    bool done;

    if (buttons < 1 || buttons > 3 || wcslen(text) < 1)
        return -2;
    wcscpy(copy, text);
    dialog_push();
    surface_darken(surface);
    button[0] = 0;
    button[1] = 0;
    button[2] = 0;
    button[3] = 0;
    done = false;
    result = -1;
    image = surface_load_cached(L"dialog.bmp", 0x10);
    surface_blit(surface, 0xaa, 0x32, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);
    surface_release(image);
    switch (buttons) {
    case 1:
        button[0] = button_create_standard(surface, 0x1d6, 0x11c, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_SMALL);
        button[1] = button_create_standard(surface, 0xaa, 0x11c, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_SMALL);
        // the font that fits both texts isn't used: they are written in TEXTSIZE_LARGE
        font = text_fit_font(surface, 0x50, 0x22, eqText.strings[SISATEXT_NOBUTTON], 0x19, 0);   // 0x1007ff60
        text_fit_font(surface, 0x50, 0x22, eqText.strings[SISATEXT_YESBUTTON], font, 0);   // 0x1007ff60
        button_text(button[0], TEXTCOLOR_BLACK, eqText.strings[SISATEXT_NOBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
        button_text(button[1], TEXTCOLOR_BLACK, eqText.strings[SISATEXT_YESBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
        break;
    case 2:
        button[0] = button_create_standard(surface, 0xaa, 0x11c, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_SMALL);
        button[1] = button_create_standard(surface, 0x1d6, 0x11c, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_SMALL);
        button_text(button[0], TEXTCOLOR_BLACK, L"A", TEXTSIZE_LARGE, 0);
        button_text(button[1], TEXTCOLOR_BLACK, L"B", TEXTSIZE_LARGE, 0);
        break;
    case 3:
        button[0] = button_create_standard(surface, 0xaa, 0x11c, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_SMALL);
        button[1] = button_create_standard(surface, 0, 0x11c, UIPLACE_BOTTOM | UIPLACE_CENTER_X, UISTANDARD_SMALL);
        button[2] = button_create_standard(surface, 0x1d6, 0x11c, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_SMALL);
        button_text(button[0], TEXTCOLOR_BLACK, L"A", TEXTSIZE_LARGE, 0);
        button_text(button[1], TEXTCOLOR_BLACK, L"B", TEXTSIZE_LARGE, 0);
        button_text(button[2], TEXTCOLOR_BLACK, L"C", TEXTSIZE_LARGE, 0);
        break;
    }
    box = textbox_create(surface, 0xdc, 0x64, 0xc8, 0x86, 0xa, TEXTCOLOR_DARK_BROWN, normalFont, 0);   // 0x1005e1c0
    textbox_add_lines(box, copy);
    while (!done) {
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_CLICK:
                for (i = 0; i < 4; i++) {
                    if (event->element == button[i]) {
                        done = true;
                        result = i;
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
    for (i = 0; i < 4; i++) {
        if (button[i] != 0)
            button_destroy(button[i]);
    }
    dialog_pop();
    return result;
}
